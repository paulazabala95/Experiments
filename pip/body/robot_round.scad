// "Pip" v2 — original desk companion robot body, round head
// Board: Waveshare ESP32-S3-Touch-LCD-1.46B (round 1.46" display), servo: SG90
// Units mm. Parts: head_front, face_plate, head_back, body, base, arm, arm_fixed, antennas
// MEASURE YOUR BOARD and adjust board_d / board_t before printing.

part = "assembly";
accent = [1,1,1];          // preview colour for arms + antennas
main   = [0.98,0.74,0.82]; // preview colour for head + body

$fn = 72;

// ---------- board (verify with calipers) ----------
board_d  = 47.0;
board_t  = 15.0;
window_d = 38.0;
fit      = 0.4;

// ---------- head (ellipsoid) ----------
ha = 34;  hb = 30;  hc = 34;   // semi-axes x (width), y (depth), z (height)
wall = 2.4;
bh = 52;                       // body height
head_z = bh + hc - 3;          // head centre
split_y = 0;

fp_d = 58;        // round face plate diameter
cap_t = 3;        // face plate thickness
ring_t = 1.6; ring_h = 5;

// ---------- body ----------
bw = 62; bd = 48;
neck_od = 20; neck_id = 15; neck_h = 7;
sv_w = 23.0; sv_h = 12.6; sv_shaft_off = 5.5;
arm_z = bh*0.5;

// ---------- helpers ----------
module ell(a,b,c) { scale([a,b,c]) sphere(1, $fn=96); }
module head_ell(d=0) { translate([0,0,head_z]) ell(ha-d, hb-d, hc-d); }
module ycyl(d, y0, len) { translate([0,y0,head_z]) rotate([-90,0,0]) cylinder(d=d, h=len); }
module heart(s) {
    scale(s) union() {
        translate([-0.5,0]) circle(0.62);
        translate([ 0.5,0]) circle(0.62);
        polygon([[-1.05,-0.3],[1.05,-0.3],[0,-1.6]]);
    }
}
// y of the face plate's inner surface at radius r (used to seat the board)
function cap_inner_y(r) = -(hb-cap_t) * sqrt(1 - pow(r/(ha-cap_t),2));
screen_y = cap_inner_y(board_d/2 + fit);

// ---------- head ----------
ant_x = 13; ant_y = 7;
function top_z(x) = head_z + hc*sqrt(1 - pow(x/ha,2));

module head_shell() {
    difference() {
        head_ell(0);
        head_ell(wall);
        ycyl(fp_d+fit, -hb-2, hb);                                     // face opening
        translate([0,0,head_z-hc-1]) cylinder(d=neck_od+fit, h=wall+4); // neck hole
        for (i=[-2:2]) translate([i*7-1.5, hb-8, head_z-2]) cube([3, 10, 16]); // sound slots
        for (x=[-ant_x, ant_x]) translate([x, ant_y, top_z(x)-8]) cylinder(d=5.4, h=12); // antenna holes
    }
}
module lip() {
    w = wall;
    difference() {
        union() {
            intersection() {
                translate([0,0,head_z]) ell(ha-w-0.3, hb-w-0.3, hc-w-0.3);
                translate([-100, split_y-3, 0]) cube([200, 7, 300]);
            }
            intersection() {
                translate([0,0,head_z]) ell(ha-w+0.3, hb-w+0.3, hc-w+0.3);
                translate([-100, split_y-3, 0]) cube([200, 3, 300]);
            }
        }
        translate([0,0,head_z]) ell(ha-w-1.9, hb-w-1.9, hc-w-1.9);
        translate([0,0,head_z-hc-1]) cylinder(d=neck_od+5, h=12);
    }
}
module head_front() {
    intersection() { head_shell(); translate([-100,-100,0]) cube([200, 100+split_y, 300]); }
    lip();
}
module head_back() {
    intersection() { head_shell(); translate([-100,split_y,0]) cube([200, 100, 300]); }
}
module face_plate() {
    difference() {
        union() {
            // curved cap, flush with the head surface
            difference() {
                intersection() { head_ell(0); ycyl(fp_d, -hb-2, hb); }
                head_ell(cap_t);
            }
            // retaining flange (plate goes in from the inside, before closing the head)
            intersection() {
                difference() { head_ell(wall+0.2); head_ell(wall+1.6); }
                difference() { ycyl(fp_d+6, -hb-2, hb-6); ycyl(fp_d-2, -hb-3, hb); }
            }
            // board cradle ring
            difference() {
                ycyl(board_d+fit+2*ring_t, screen_y-1.5, ring_h+1.5);
                ycyl(board_d+fit, screen_y, ring_h+2);
            }
        }
        // window: soft cone from the front down to the screen
        ycyl(window_d, -hb-5, hb);
        translate([0,-hb-1,head_z]) rotate([-90,0,0])
            cylinder(d1=window_d+10, d2=window_d, h=hb-1+screen_y);
        // USB-C notch at the bottom of the ring
        translate([-8, screen_y-2, head_z-board_d/2-ring_t-3]) cube([16, ring_h+4, 6]);
    }
}
module antenna() {
    cylinder(d=5, h=7);                 // peg into head
    translate([0,0,7]) cylinder(d=7, h=1.2); // collar
    translate([0,0,7]) cylinder(d=4.5, h=10);
    translate([0,0,19]) sphere(d=10);
}
module antennas() { for (x=[-8,8]) translate([x,0,0]) antenna(); }

// ---------- body ----------
module body_outer() {
    pts = [[0,0],[27,0],[29.5,3],[31,12],[31,22],[29.5,32],[26,41],[21,48],[15,51.5],[0,52]];
    scale([1, bd/bw, 1]) rotate_extrude($fn=96) polygon(pts);
}
module paddle() { hull() { cylinder(d=15, h=6); translate([0,-18,0]) cylinder(d=13, h=6); } }

module body() {
    difference() {
        union() {
            body_outer();
            translate([0,0,bh-1]) cylinder(d=neck_od, h=neck_h+1);
            for (x=[-14,14]) translate([x,-bd/2+8,0]) scale([1,1.4,0.6]) cylinder(d=16, h=6);
        }
        intersection() {
            translate([0,0,-0.01]) scale([(bw-5)/bw, (bd-5)/bd, (bh-2.6)/bh]) body_outer();
            translate([-100,-100,-1]) cube([200,200,bh-2.6+1]);
        }
        translate([0,0,bh-5]) cylinder(d=neck_id, h=neck_h+10);
        translate([22, -sv_w/2+sv_shaft_off/2, arm_z-sv_h/2]) cube([14, sv_w, sv_h]); // servo window
        translate([-38, 0, arm_z]) rotate([0,90,0]) cylinder(d=5.4, h=12);            // fixed-arm peg hole
        translate([0,-31*bd/bw+1.2,bh*0.38]) rotate([90,0,0]) linear_extrude(4) heart(5);
        translate([-7, bd/2-12, -1]) cube([14, 14, 9]);                                // cable exit
    }
}
module base() {
    difference() {
        intersection() {
            translate([0,0,-0.01]) scale([(bw-5-fit*2)/bw, (bd-5-fit*2)/bd, 1]) body_outer();
            translate([-100,-100,0]) cube([200,200,2]);
        }
        translate([-7.4, bd/2-14, -1]) cube([14.8, 14, 4]);
    }
}
module arm() {   // servo arm, fits SG90 single horn
    difference() {
        paddle();
        translate([0,0,-0.01]) hull() { cylinder(d=7.4, h=1.8); translate([0,-15,0]) cylinder(d=4.4, h=1.8); }
        translate([0,0,-1]) cylinder(d=2.2, h=10);
        translate([0,0,4]) cylinder(d=4.6, h=3);
    }
}
module arm_fixed() {   // left arm, peg glues into body
    paddle();
    translate([0,0,-6]) cylinder(d=5, h=6.2);
}

// ---------- output ----------
if (part == "assembly") {
    color(main) { head_front(); head_back(); face_plate(); body(); }
    color([0.08,0.06,0.14]) ycyl(window_d+1, screen_y-0.2, 0.4);   // screen
    color([0.75,0.6,1]) for (x=[-8,8]) translate([x, screen_y-0.4, head_z+2]) rotate([90,0,0])
        linear_extrude(0.3) difference(){ circle(5); circle(3.4); translate([-6,-6]) square([12,6]); }
    color(accent) {
        for (s=[-1,1]) translate([s*ant_x, ant_y, top_z(s*ant_x)-6]) rotate([0, s*12, 0]) antenna();
        translate([33, 0, arm_z]) rotate([0,-22,0]) rotate([80,0,0]) rotate([0,90,0]) arm();
        translate([-32, 0, arm_z]) rotate([0,22,0]) rotate([80,0,0]) rotate([0,-90,0]) arm_fixed();
    }
}
else if (part == "head_front") head_front();
else if (part == "head_back")  head_back();
else if (part == "face_plate") face_plate();
else if (part == "body")       body();
else if (part == "base")       base();
else if (part == "arm")        arm();
else if (part == "arm_fixed")  arm_fixed();
else if (part == "antennas")   antennas();
