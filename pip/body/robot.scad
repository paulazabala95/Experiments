// "Pip" v3 — original desk companion robot body, rounded-square head
// Board: Waveshare ESP32-S3-Touch-LCD-1.46B (round 1.46" display), servo: SG90
// Units mm. Parts: head_front, face_plate, head_back, body, base, arm, arm_fixed, antennas
// MEASURE YOUR BOARD and adjust board_d / board_t before printing.

part = "assembly";
accent = [0.60,0.68,0.53]; // sage green: arms + antennas
main   = [0.98,0.74,0.82]; // preview colour for head + body

$fn = 72;

// ---------- board (verify with calipers) ----------
board_d  = 47.0;
board_t  = 15.0;
window_d = 38.0;
fit      = 0.4;

// ---------- head (rounded square) ----------
hw = 70; hd = 56; hh = 64; hr = 16; wall = 2.4;
bh = 52;
head_z = bh + hh/2;
split_y = 6;
fp_w = 58; fp_r = 14; fp_t = 3; fp_open = 53;
ring_t = 1.6; ring_h = 5;

module rbox(w, d, h, r) {
    hull() for (x=[-1,1], y=[-1,1], z=[-1,1])
        translate([x*(w/2-r), y*(d/2-r), z*(h/2-r)]) sphere(r);
}
module rrect(w, h, r, t) { linear_extrude(t) offset(r) square([w-2*r, h-2*r], center=true); }

ant_x = 14; ant_y = split_y + 8;
function top_z(x) = head_z + hh/2;

module head_shell() {
    difference() {
        translate([0,0,head_z]) rbox(hw, hd, hh, hr);
        translate([0,0,head_z]) rbox(hw-2*wall, hd-2*wall, hh-2*wall, hr-wall);
        translate([0,-hd/2-1,head_z]) rotate([-90,0,0]) rrect(fp_open, fp_open, fp_r-2, wall+4);
        translate([0,-hd/2-1,head_z]) rotate([-90,0,0]) rrect(fp_w+fit, fp_w+fit, fp_r, 1+1.6);
        translate([0,0,head_z-hh/2-1]) cylinder(d=neck_od+fit, h=wall+2);
        for (i=[-2:2]) translate([i*7-1.5, hd/2-wall-1, head_z+4]) cube([3, wall+2, 18]);
        for (x=[-ant_x, ant_x]) translate([x, ant_y, head_z+hh/2-6]) cylinder(d=5.4, h=10);
    }
}
module lip() {
    iw = hw-2*wall; id_ = hd-2*wall; ih = hh-2*wall; ir = hr-wall;
    difference() {
        union() {
            intersection() {
                translate([0,0,head_z]) rbox(iw-0.6, id_-0.6, ih-0.6, ir-0.3);
                translate([-hw, split_y-3, 0]) cube([2*hw, 7, 300]);
            }
            intersection() {
                translate([0,0,head_z]) rbox(iw+0.6, id_+0.6, ih+0.6, ir+0.3);
                translate([-hw, split_y-3, 0]) cube([2*hw, 3, 300]);
            }
        }
        translate([0,0,head_z]) rbox(iw-3, id_-3, ih-3, ir-1.5);
        translate([0,0,head_z-hh/2-1]) cylinder(d=neck_od+4, h=10);
    }
}
module head_front() {
    intersection() { head_shell(); translate([-hw,-hd,0]) cube([2*hw, hd+split_y, 300]); }
    lip();
}
module head_back() {
    intersection() { head_shell(); translate([-hw,split_y,0]) cube([2*hw, hd, 300]); }
}
fp_y0 = -hd/2 + 1.6 - fp_t;
screen_y = fp_y0 + fp_t;
module face_plate() {
    difference() {
        union() {
            translate([0,fp_y0,head_z]) rotate([-90,0,0]) rrect(fp_w, fp_w, fp_r, fp_t);
            translate([0,fp_y0+fp_t,head_z]) rotate([-90,0,0]) difference() {
                cylinder(d=board_d+fit+2*ring_t, h=ring_h);
                translate([0,0,-1]) cylinder(d=board_d+fit, h=ring_h+2);
            }
        }
        translate([0,fp_y0-1,head_z]) rotate([-90,0,0]) cylinder(d=window_d, h=fp_t+2);
        translate([0,fp_y0-0.01,head_z]) rotate([-90,0,0]) cylinder(d1=window_d+3, d2=window_d, h=1.5);
        translate([-8,fp_y0+fp_t-1,head_z-board_d/2-ring_t-2]) cube([16, ring_h+2, 6]);
    }
}
module antenna() {
    cylinder(d=5, h=6);
    translate([0,0,6]) cylinder(d=7, h=1.2);
    translate([0,0,6]) cylinder(d=4.5, h=8);
    translate([0,0,15]) sphere(d=10);
}
module antennas() { for (x=[-8,8]) translate([x,0,0]) antenna(); }

// ---------- body ----------
bw = 62; bd = 48;
neck_od = 20; neck_id = 15; neck_h = 7;
sv_w = 23.0; sv_h = 12.6; sv_shaft_off = 5.5;
arm_z = bh*0.5;

// ---------- helpers ----------
module heart(s) {
    scale(s) union() {
        translate([-0.5,0]) circle(0.62);
        translate([ 0.5,0]) circle(0.62);
        polygon([[-1.05,-0.3],[1.05,-0.3],[0,-1.6]]);
    }
}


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
    color([0.08,0.06,0.14]) translate([0,screen_y-1.2,head_z]) rotate([-90,0,0]) cylinder(d=window_d+1, h=0.4); // screen
    color([0.75,0.6,1]) for (x=[-8,8]) translate([x, screen_y-1.4, head_z+2]) rotate([90,0,0])
        linear_extrude(0.3) difference(){ circle(5); circle(3.4); translate([-6,-6]) square([12,6]); }
    color(accent) {
        for (s=[-1,1]) translate([s*ant_x, ant_y, top_z(0)-5]) rotate([0, s*10, 0]) antenna();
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
