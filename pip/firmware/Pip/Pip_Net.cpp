#include "Pip_Net.h"
#include "pip_config.h"
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

static WebServer server(80);
static PipCommandHandler on_command = NULL;
static bool mdns_started = false;

// command handed over from the poller task (core 0) to loop() (core 1)
static SemaphoreHandle_t pending_lock;
static PipCommand pending;
static volatile bool has_pending = false;

// ---------- tiny JSON reader: enough for {"mood":"happy","say":"hi","wave":true} ----------
static String json_value(const String &json, const char *key) {
  String k = String("\"") + key + "\"";
  int i = json.indexOf(k);
  if (i < 0) return "";
  i = json.indexOf(':', i + k.length());
  if (i < 0) return "";
  i++;
  while (i < (int)json.length() && isspace((unsigned char)json[i])) i++;
  if (i >= (int)json.length()) return "";
  if (json[i] == '"') {                      // string value
    String out;
    for (int j = i + 1; j < (int)json.length(); j++) {
      char c = json[j];
      if (c == '\\' && j + 1 < (int)json.length()) { out += json[++j]; continue; }
      if (c == '"') break;
      out += c;
    }
    return out;
  }
  int j = i;                                  // true / false / number
  while (j < (int)json.length() && json[j] != ',' && json[j] != '}' && !isspace((unsigned char)json[j])) j++;
  return json.substring(i, j);
}
static bool truthy(const String &v) { return v == "true" || v == "1" || v == "yes"; }

static PipCommand from_json(const String &body) {
  PipCommand c;
  c.mood = json_value(body, "mood");
  c.say  = json_value(body, "say");
  c.wave = truthy(json_value(body, "wave"));
  c.tap  = truthy(json_value(body, "tap"));
  return c;
}

// ---------- web server ----------
static void reply_ok(void) {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", "{\"ok\":true}");
}
static void handle_do(void) {
  // works with query parameters (?mood=happy&say=Hi&wave=1) or a JSON body
  PipCommand c;
  if (server.hasArg("plain")) c = from_json(server.arg("plain"));
  if (server.hasArg("mood")) c.mood = server.arg("mood");
  if (server.hasArg("say"))  c.say  = server.arg("say");
  if (server.hasArg("wave")) c.wave = truthy(server.arg("wave"));
  if (server.hasArg("tap"))  c.tap  = truthy(server.arg("tap"));
  if (on_command) on_command(c);
  reply_ok();
}
static void handle_root(void) {
  String s = "<html><body style='font-family:sans-serif'><h2>Pip</h2>"
             "<p><a href='/do?mood=happy&say=Hello!'>happy</a> | "
             "<a href='/do?mood=love'>love</a> | "
             "<a href='/do?mood=surprised'>surprised</a> | "
             "<a href='/do?mood=sleepy'>sleepy</a> | "
             "<a href='/do?mood=sad'>sad</a> | "
             "<a href='/do?mood=thinking'>thinking</a> | "
             "<a href='/do?mood=angry'>angry</a> | "
             "<a href='/do?mood=shy'>shy</a> | "
             "<a href='/do?mood=neutral'>neutral</a></p>"
             "<p><a href='/do?wave=1'>wave</a> | <a href='/do?tap=1'>tap</a></p>"
             "</body></html>";
  server.send(200, "text/html", s);
}

// ---------- n8n poller (runs on core 0, never touches the screen) ----------
static void poll_task(void *arg) {
  (void)arg;
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(POLL_SECONDS * 1000UL));
    if (WiFi.status() != WL_CONNECTED) continue;

    String url = N8N_POLL_URL;
    HTTPClient http;
    WiFiClientSecure secure;
    WiFiClient plain;
    bool ok;
    if (url.startsWith("https")) { secure.setInsecure(); ok = http.begin(secure, url); }
    else                         { ok = http.begin(plain, url); }
    if (!ok) continue;
    http.setTimeout(8000);

    int code = http.GET();
    if (code == 200) {
      String body = http.getString();
      PipCommand c = from_json(body);
      if (c.mood.length() || c.say.length() || c.wave || c.tap) {
        xSemaphoreTake(pending_lock, portMAX_DELAY);
        pending = c;
        has_pending = true;
        xSemaphoreGive(pending_lock);
      }
    }
    http.end();
  }
}

// ---------- public ----------
void Net_Init(PipCommandHandler handler) {
  on_command = handler;
  pending_lock = xSemaphoreCreateMutex();

  WiFi.setHostname(PIP_HOSTNAME);         // must come before mode()/begin()
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);   // connects in the background

  server.on("/", handle_root);
  server.on("/do", handle_do);            // GET or POST
  server.onNotFound([]() { server.send(404, "text/plain", "Pip doesn't know that one"); });
  server.begin();

  if (strlen(N8N_POLL_URL) > 0)
    xTaskCreatePinnedToCore(poll_task, "n8n_poll", 8192, NULL, 1, NULL, 0);
}

void Net_Loop(void) {
  if (WiFi.status() == WL_CONNECTED && !mdns_started) {
    mdns_started = MDNS.begin(PIP_HOSTNAME);
    if (mdns_started) MDNS.addService("http", "tcp", 80);
  }
  server.handleClient();

  if (has_pending && on_command) {
    xSemaphoreTake(pending_lock, portMAX_DELAY);
    PipCommand c = pending;
    has_pending = false;
    xSemaphoreGive(pending_lock);
    on_command(c);
  }
}

bool   Net_Connected(void) { return WiFi.status() == WL_CONNECTED; }
String Net_IP(void)        { return WiFi.localIP().toString(); }
