// =====================================================================
//  VHS mould-cleaner — all parts.  Pick a part with the Customizer
//  dropdown, or from the command line:  -D part=\"roller\"
//  Every printable part is exported in its print orientation.
// =====================================================================
include <params.scad>

part = "assembly"; // [assembly, fit_test, hub_gauge, hub_driver, roller, roller_seat, door_wedge, pad_block, pad_clamp, tension_arm, magnet_cap, as5600_bracket, flex_clamp, enclosure, enclosure_lid, enclosure_assembly, deck, deck_left, deck_right, splice_bar, leg, spacer, pivot_tube]
// deck_left / deck_right / splice_bar are only for beds too small for the one-piece deck

// ---------------------------------------------------------------- helpers
function rot2(p, a) = [p[0]*cos(a) - p[1]*sin(a), p[0]*sin(a) + p[1]*cos(a)];
function pad_centre(i)   = pads[i][0] + rot2([0, -pad_r], pads[i][1]);
function pad_pt(i, lp)   = pad_centre(i) + rot2(lp, pads[i][1]);
arm_roller = arm_pivot + arm_vec;
// end-stop post: touches the arm plate's edge (half-width 5) after arm_stop_deg of rotation
arm_ang      = atan2(arm_vec[1], arm_vec[0]);
arm_stop_ang = arm_ang + arm_stop_deg + asin((5 + arm_stop_d/2) / arm_stop_r);
arm_stop_pos = arm_pivot + arm_stop_r * [cos(arm_stop_ang), sin(arm_stop_ang)];
// spring: hook on the arm, post on the deck placed for spring_preload at the end stop
arm_hook   = arm_pivot + arm_hook_frac * arm_vec;
function rot2(v, a) = [v[0]*cos(a) - v[1]*sin(a), v[0]*sin(a) + v[1]*cos(a)];
spring_len0 = spring_body + 2*(spring_loop_id + spring_wire - 1.5);   // unstretched, pin to pin
spring_post = arm_pivot + rot2(arm_hook_frac * arm_vec, arm_stop_deg)
              + (spring_len0 + spring_preload) * [cos(spring_dir), sin(spring_dir)];
spring_z    = arm_plate_z0 + arm_plate_t + m3_nut_h;   // loops sit on this level
hubs = [[-hub_spacing/2, 0], [hub_spacing/2, 0]];
shaft_top = -deck_t - motor_drop + nema_shaft_len;
driver_z0 = -deck_t - motor_drop + nema_boss_h + 0.5;
leg_pos = [for (sx = [-1, 1], y = [deck_y0 + 8, deck_y1 - 8]) [sx*(deck_x - 8), y]];

module slot2d(len, d) {
    hull() { translate([-len/2, 0]) circle(d = d); translate([len/2, 0]) circle(d = d); }
}
module d_shaft2d(d, flat) {
    intersection() {
        circle(d = d);
        translate([-d, -d]) square([d + d/2 - flat, 2*d]);
    }
}
module insert_hole(depth = insert_h + 0.5) { cylinder(d = insert_d, h = depth); }

// ------------------------------------------------------------- hub driver
module spindle() {
    cylinder(d = spindle_d, h = spindle_len - 1);
    translate([0, 0, spindle_len - 1]) cylinder(d1 = spindle_d, d2 = spindle_d - 2, h = 1);
    for (i = [0 : spindle_keys - 1]) rotate(i * 360 / spindle_keys)
        hull() {
            translate([spindle_d/2 - 0.5, -key_w/2, 0]) cube([key_h + 0.5, key_w, spindle_len - 4]);
            translate([spindle_d/2 - 0.5, -key_w/2, 0]) cube([0.5, key_w, spindle_len - 2]);
        }
}

// world coordinates (sits on motor shaft, top of table at table_top_z)
module hub_driver_world() {
    cone_z = table_top_z - 2 - 4;
    difference() {
        union() {
            translate([0, 0, driver_z0]) cylinder(d = 16, h = cone_z - driver_z0);
            translate([0, 0, cone_z]) cylinder(d1 = 16, d2 = table_d, h = 4);
            translate([0, 0, table_top_z - 2]) cylinder(d = table_d, h = 2);
            translate([0, 0, table_top_z]) spindle();
        }
        // D bore for the motor shaft
        translate([0, 0, driver_z0 - eps])
            linear_extrude(shaft_top - driver_z0 + 0.5) d_shaft2d(nema_shaft_d + 0.15, nema_flat);
        // M3x6 socket-head screw onto the shaft flat, nut slides in from below.
        // Flat spot face at x = 7.5 seats the head; tip reaches 0.5 mm past the flat.
        sz = driver_z0 + driver_screw_z;
        translate([0, 0, sz]) rotate([0, 90, 0]) cylinder(d = m3_clear, h = 20);
        translate([7.5, -5, sz - 5]) cube([5, 10, 10]);
        translate([4.0, -(m3_nut_af + 0.4)/2, driver_z0 - eps])
            cube([m3_nut_h + 0.4, m3_nut_af + 0.4, driver_screw_z + (m3_nut_af + 0.4)/2]);
    }
}
// the whole set-screw thread must land on the shaft's flat
assert(driver_z0 + driver_screw_z - 1.5 >= shaft_top - nema_flat_len, "hub-driver set screw misses the shaft flat");
assert(leg_h > motor_drop + nema_len + 3, "legs too short for the motors");
module hub_driver() { translate([0, 0, -driver_z0]) hub_driver_world(); }

// ----------------------------------------------------------------- roller
module roller() {
    L = roller_len;
    fd = roller_od + 2*flange_h;
    difference() {
        union() {
            cylinder(d = fd, h = flange_t);
            cylinder(d = roller_od, h = L);
            translate([0, 0, L - flange_t - flange_h]) cylinder(d1 = roller_od, d2 = fd, h = flange_h);
            translate([0, 0, L - flange_t]) cylinder(d = fd, h = flange_t);
        }
        translate([0, 0, -eps]) cylinder(d = brg_od + press, h = brg_w);
        translate([0, 0, L - brg_w + eps]) cylinder(d = brg_od + press, h = brg_w);
        cylinder(d = brg_id + 2, h = 3*L, center = true);
    }
}

// Spacer between the washer stack and a roller: the nub presses only on the
// bearing's inner ring, so the washers never touch the spinning outer ring.
module roller_seat() {
    difference() {
        union() {
            cylinder(d = 8, h = seat_t);
            cylinder(d = brg_inner_ring_d, h = seat_h);
        }
        cylinder(d = m3_clear, h = 10, center = true);
    }
}

// ------------------------------------------------------------ door wedge
// Pushed (back face first) into the gap between the cassette top and the
// open door. Local frame: base on the cassette top, front face at y = 0,
// block extends back towards -Y, pull tab sticks out forwards (+Y).
module door_wedge() {
    difference() {
        union() {
            // block, with its back top edge chamfered so it slides in under the door
            hull() {
                translate([-wedge_w/2, -wedge_d, 0]) cube([wedge_w, wedge_d, eps]);
                translate([-wedge_w/2, -wedge_d + 2, 0]) cube([wedge_w, wedge_d - 2, wedge_h]);
                translate([-wedge_w/2, -wedge_d, 0]) cube([wedge_w, wedge_d, wedge_h - 2]);
            }
            // pull tab, level with the base so it prints flat
            hull() {
                translate([-6, -eps, 0]) cube([12, eps, 2.4]);
                translate([0, wedge_tab - 4, 0]) cylinder(r = 5, h = 2.4);
            }
        }
        translate([0, wedge_tab - 4, -1]) cylinder(d = 5, h = 5);   // finger / hook hole
    }
}

// -------------------------------------------------------------- pad block
// local frame: nose centre at origin, nose faces +Y, base at z = 0
module pad_block() {
    difference() {
        linear_extrude(pad_h) hull() {
            circle(r = pad_r);
            translate([-pad_r, -pad_body]) square([2*pad_r, 1]);
        }
        for (p = pad_holes_local) translate([p[0], p[1], -eps]) insert_hole();
        // insert for the clamp plate on the back face
        translate([0, -pad_body - eps, pad_h/2]) rotate([-90, 0, 0]) insert_hole();
        // grip grooves on the back face so the pad ends don't slip
        for (z = [3 : 3 : pad_h - 3]) translate([-pad_r - 1, -pad_body - 0.5, z]) cube([2*pad_r + 2, 1, 0.8]);
    }
}
module pad_clamp() {
    difference() {
        translate([-pad_r - 1, 0, 0]) cube([2*pad_r + 2, pad_h - 4, 3]);
        translate([0, (pad_h - 4)/2, -1]) cylinder(d = m3_clear, h = 5);
    }
}

// ------------------------------------------------------------ tension arm
module tension_arm_world() {
    z0 = arm_plate_z0; z1 = z0 + arm_plate_t;
    difference() {
        union() {
            translate([arm_pivot[0], arm_pivot[1], arm_boss_h])
                cylinder(d = brg_inner_ring_d, h = 0.5 + eps);
            translate([arm_pivot[0], arm_pivot[1], arm_boss_h + 0.5]) cylinder(d = 10, h = z1 - arm_boss_h - 0.5);
            translate([0, 0, z0]) linear_extrude(arm_plate_t) hull() {
                translate(arm_pivot) circle(d = 10);
                translate(arm_roller) circle(d = 10);
            }
        }
        translate([arm_pivot[0], arm_pivot[1], 0]) cylinder(d = m3_clear, h = 100);
        // deep head recess so the pivot also uses an M3x30
        // (deepened by the seat + washer stack so the bolt tip still reaches the magnet-cap nut)
        translate([arm_pivot[0], arm_pivot[1], z1 - 7 - (seat_h + shim_nom - 0.5) - pivot_drop]) cylinder(d = m3_head_d + 0.4, h = 20);
        translate([arm_roller[0], arm_roller[1], 0]) cylinder(d = m3_clear, h = 100);
        // spring hook: M3x8 up from below, nut on top, spring loop over the 3.6 mm of shank above the nut
        translate([arm_hook[0], arm_hook[1], 0]) cylinder(d = m3_clear, h = 100);
        // head recessed 2 mm into the plate so it clears the tension roller's flange
        translate([arm_hook[0], arm_hook[1], z0 - 5]) cylinder(d = m3_head_d + 0.4, h = 5 + 2);
    }
}
module tension_arm() {
    // flip so the arm plate prints flat on the bed
    translate([0, 0, arm_plate_z0 + arm_plate_t]) rotate([180, 0, 0])
        translate([-arm_pivot[0], -arm_pivot[1], 0]) tension_arm_world();
}

// Magnet on the bottom (faces the AS5600). The nut slides in from the side and is
// trapped under a solid top wall, so tightening the pivot bolt pulls the cap up
// against the washer. Drawn as installed: magnet face down at z = 0.
cap_nut_z = magnet_cap_h - cap_wall - (m3_nut_h + 0.3);   // floor of the nut slot
module magnet_cap() {
    h = magnet_cap_h;
    nut_w = m3_nut_af + 0.3;
    difference() {
        cylinder(d = 10, h = h);
        translate([0, 0, -eps]) cylinder(d = magnet_d + 0.15, h = magnet_h + 0.1);      // magnet, bottom
        translate([0, 0, cap_nut_z]) {
            cylinder(d = nut_w/cos(30), h = m3_nut_h + 0.3, $fn = 6);                 // nut
            translate([0, -nut_w/2, 0]) cube([10, nut_w, m3_nut_h + 0.3]);           // side slot to put it in
        }
        cylinder(d = m3_clear, h = 3*h, center = true);
    }
}
// bolt must go right through the nut but stay clear of the magnet
pivot_tip = arm_plate_z0 + arm_plate_t - 7 - (seat_h + shim_nom - 0.5) - pivot_drop - 30;   // M3x30
assert(pivot_tip - as_cap_bot <= cap_nut_z + 0.3, "pivot bolt doesn't reach through the cap nut");
assert(pivot_tip - as_cap_bot >= magnet_h + 0.6, "pivot bolt touches the magnet");

// ------------------------------------------------------------------- deck
module fence() {
    xi = cas_w/2 + fence_clr;
    difference() {
        union() {
            translate([-deck_x, deck_y0, 0]) cube([2*deck_x, fence_wall, fence_h]);
            for (s = [-1, 1]) {
                x0 = s > 0 ? xi : -deck_x;
                translate([x0, deck_y0, 0]) cube([fence_wall, y_front - 2 - deck_y0, fence_h]);
                // end-of-tape sensor tower
                translate([x0, sensor_y - 6, 0]) cube([fence_wall, 12, tape_cz + 6]);
            }
        }
        // finger notches for lifting the cassette out
        for (s = [-1, 1]) translate([s*(xi + fence_wall/2), 0, fence_h]) rotate([0, 90, 0])
            cylinder(d = 12, h = fence_wall + 2, center = true);
        // phototransistor holes, aimed back along the 7° light path to the lamp
        for (s = [-1, 1]) translate([s*(xi + fence_wall/2), sensor_y, tape_cz])
            rotate([0, 0, s*sensor_angle]) rotate([0, 90, 0]) cylinder(d = sensor_d, h = fence_wall + 4, center = true);
    }
}

// Datum pads + reference pins (IEC 60774-1 fig 2), as on a VCR deck.
module cassette_locators() {
    for (p = datum_pads) translate([p[0], p[1], 0]) cylinder(d = 7, h = datum_z);
    for (p = [ref_pin_round, ref_pin_slot]) translate([p[0], p[1], datum_z - eps]) {
        cylinder(d = ref_pin_d, h = ref_pin_h - 0.8 + eps);
        translate([0, 0, ref_pin_h - 0.8]) cylinder(d1 = ref_pin_d, d2 = ref_pin_d - 1.4, h = 0.8);
    }
}

// End-of-tape lamp: a post that rises into the cassette's Ø12 lamp hole and
// holds the IR LED at tape height (fig 3). A thin printed cap over the LED
// diffuses the light sideways towards both sensor windows.
led_tip_z = lamp_top_z - 1.2;
module lamp_post() {
    translate([lamp_pos[0], lamp_pos[1], 0]) cylinder(d = lamp_post_d, h = lamp_top_z);
}
module lamp_led_bore() {
    translate([lamp_pos[0], lamp_pos[1], 0]) {
        // measured LED: 5.0 body, 5.48 rim, 8.58 base to tip; the rim stops at the step
        translate([0, 0, -deck_t - eps]) cylinder(d = 5.8, h = deck_t + led_tip_z - 8.58 + eps);
        cylinder(d = 5.2, h = led_tip_z);
    }
}

module deck() {
    difference() {
        union() {
            translate([-deck_x, deck_y0, -deck_t]) cube([2*deck_x, deck_y1 - deck_y0, deck_t]);
            fence();
            cassette_locators();
            lamp_post();
            // roller pedestals: washer stack + roller_seat bring the roller to roller_base_z
            for (g = guides) translate([g[0], g[1], 0])
                cylinder(d = 8, h = roller_base_z - seat_h - shim_nom);
            translate([arm_pivot[0], arm_pivot[1], 0]) cylinder(d = arm_boss_d, h = arm_boss_h);
            // arm slack end stop: catches the lower half of the arm plate's edge,
            // and stays well below the spring, which passes just over it
            translate(arm_stop_pos) cylinder(d = arm_stop_d, h = arm_plate_z0 + 2);
            // spring post: column up to the loop level, then a pin for the spring loop
            translate([spring_post[0], spring_post[1], 0]) {
                cylinder(d1 = 12, d2 = 7, h = 5);
                cylinder(d = 7, h = spring_z);
                cylinder(d = spring_pin_d, h = spring_z + 4);
                translate([0, 0, spring_z + 3.4]) cylinder(d1 = spring_pin_d, d2 = 3.0, h = 0.6);  // small lip keeps the loop on
            }
        }
        // hub drivers + motor mounting (screw heads recessed below the cassette)
        for (h = hubs) translate([h[0], h[1], 0]) {
            cylinder(d = table_d + 2, h = 50, center = true);
            for (sx = [-1, 1], sy = [-1, 1]) translate([sx*nema_hole/2, sy*nema_hole/2, 0]) {
                cylinder(d = m3_clear, h = 50, center = true);
                translate([0, 0, -m3_head_h]) cylinder(d = m3_head_d + 0.4, h = 10);
            }
        }
        // brake-release screw (heat insert from below) and end-of-tape lamp LED
        translate([brake_pos[0], brake_pos[1], -deck_t - eps]) cylinder(d = insert_d, h = deck_t + 1);
        lamp_led_bore();
        // guide roller axles
        // (M3x30 from below, head recessed so the same length suits all rollers)
        for (g = guides) translate([g[0], g[1], 0]) {
            cylinder(d = m3_clear, h = 100, center = true);
            // 1 mm deeper than the head so M3x30 still takes a full nut with 6 washers
            translate([0, 0, -deck_t - eps]) cylinder(d = m3_head_d + 0.4, h = m3_head_h + 1);
        }
        // tension-arm pivot: bearing on top of boss, bearing in deck underside
        translate([arm_pivot[0], arm_pivot[1], 0]) {
            cylinder(d = 4.5, h = 100, center = true);
            translate([0, 0, arm_boss_h - brg_w]) cylinder(d = brg_od + press, h = brg_w + eps);
            translate([0, 0, -deck_t - eps]) cylinder(d = brg_od + press, h = brg_w);
        }
        // pad block mounting slots (move pads in/out to set wrap angle)
        for (i = [0 : len(pads) - 1], lp = pad_holes_local) {
            p = pad_pt(i, lp);
            translate([p[0], p[1], 0]) rotate(pads[i][1] + 90) {
                linear_extrude(50, center = true) slot2d(pad_slot, m3_clear);
                // 2 mm head recess underneath so M3x8 reaches 4 mm into the insert
                translate([0, 0, -deck_t - eps]) linear_extrude(2) slot2d(pad_slot, m3_head_d + 0.4);
            }
        }
        // AS5600 bracket: M3x8 from the top into inserts in the bracket pillars
        for (p = as_pillars) translate([p[0], p[1], 0]) {
            cylinder(d = m3_clear, h = 50, center = true);
            translate([0, 0, -m3_head_h]) cylinder(d = m3_head_d + 0.4, h = 20);
        }
        // legs: screws from the top into inserts in the legs
        for (p = leg_pos) translate([p[0], p[1], 0]) {
            cylinder(d = m3_clear, h = 50, center = true);
            translate([0, 0, -m3_head_h]) cylinder(d = m3_head_d + 0.4, h = 20);
        }
        // splice bar inserts (deck underside) — only needed for a split deck
        if (deck_split)
            for (y = splice_ys, sx = [-1, 1]) translate([sx*7, y, -deck_t - eps])
                insert_hole(min(insert_h + 0.5, deck_t - 1));
    }
}

module deck_half(side) {
    intersection() {
        deck();
        translate([side < 0 ? -200 : 0, -200, -50]) cube([200, 400, 100]);
    }
}

// --------------------------------------------------------- AS5600 bracket
// Hangs under the deck at the arm pivot. The board sits chip-up on the plate,
// centred under the magnet. It slides in sideways under the notched pillar feet, so it has
// no header pins: the cable is soldered on from the chip side. The slots clear solder tails.
as_cap_bot    = -deck_t - 0.5 - magnet_cap_h;        // magnet face (0.5 = washer)
as_board_top  = as_cap_bot - as_gap - as_chip_h;
as_plate_top  = as_board_top - as_board_t;
as_pillars    = [arm_pivot + [0, as_pillar_off], arm_pivot - [0, as_pillar_off]];
as_relief_y   = as_board/2 + 0.4;                    // board edge + clearance
as_relief_h   = as_board_t + 1.0;                    // board + room for edge solder
assert(as_pillar_off + 4 - as_relief_y >= 4, "AS5600 pillar foot too thin after board relief");
assert(-deck_t - insert_h - 0.5 - (as_plate_top + as_relief_h) >= 3, "board relief reaches the pillar insert");

module as5600_bracket_world() {
    px = arm_pivot[0]; py = arm_pivot[1];
    difference() {
        union() {
            translate([px - as_board/2, py - as_pillar_off - 4, as_plate_top - as_plate_t])
                cube([as_board, 2*as_pillar_off + 8, as_plate_t]);
            // pillars stay where the deck holes are; their inner feet are cut back so the
            // 23.6 mm board drops in between them
            for (p = as_pillars) difference() {
                translate([p[0], p[1], as_plate_top - eps])
                    cylinder(d = 8, h = -deck_t - as_plate_top + eps);
                translate([px - 5, py - as_relief_y, as_plate_top - 2*eps])
                    cube([10, 2*as_relief_y, as_relief_h]);
            }
        }
        // pillar tops: inserts for M3x8 screws down through the deck
        for (p = as_pillars) translate([p[0], p[1], -deck_t - insert_h - 0.5 + eps]) insert_hole();
        // board mounting inserts (through)
        for (sx = [-1, 1], sy = [-1, 1])
            translate([px + sx*as_hole_sp/2, py + sy*as_hole_sp/2, as_plate_top - as_plate_t - 1])
                cylinder(d = insert_d, h = as_plate_t + 2);
        // slots for the two header rows
        for (sx = [-1, 1]) translate([px + sx*7 - 3, py - 5.5, as_plate_top - as_plate_t - 1])
            cube([6, 11, as_plate_t + 2]);
    }
}
module as5600_bracket() {
    translate([0, 0, -(as_plate_top - as_plate_t)])
        translate([-arm_pivot[0], -arm_pivot[1], 0]) as5600_bracket_world();
}

module splice_bar() {
    y0 = splice_ys[0] - 8; y1 = splice_ys[len(splice_ys) - 1] + 8;
    difference() {
        translate([-splice_w/2, y0, 0]) cube([splice_w, y1 - y0, 6]);
        for (y = splice_ys, sx = [-1, 1]) translate([sx*7, y, 0]) {
            cylinder(d = m3_clear, h = 20, center = true);
            translate([0, 0, -eps]) cylinder(d = m3_head_d + 0.4, h = 3);
        }
        translate([brake_pos[0], brake_pos[1], 0]) cylinder(d = 8, h = 20, center = true);  // screw + jam nut
        translate([lamp_pos[0], lamp_pos[1], 0]) cylinder(d = 6.2, h = 20, center = true);  // LED rim
    }
}

module leg() {
    difference() {
        translate([-8, -8, 0]) cube([16, 16, leg_h]);
        translate([0, 0, leg_h - insert_h - 0.5 + eps]) insert_hole();
    }
}

module spacer() {
    difference() { cylinder(d = 7, h = motor_drop); cylinder(d = m3_clear, h = 3*motor_drop, center = true); }
}

// Goes between the two arm-pivot bearings, so tightening the bolt clamps their inner rings
// against it instead of squeezing the bearings until they bind. The gap is 6 mm by design, but
// a 6.3 mm tube was too short in the first deck, so it prints as a set of longer ones: use the
// shortest that holds the upper bearing slightly proud of the boss.
pivot_tube_extra = [0.6, 0.9, 1.2, 1.5];
pivot_tube_gap = (arm_boss_h - brg_w) - (-deck_t + brg_w);
module pivot_tube(extra) {
    difference() {
        cylinder(d = 4.2, h = pivot_tube_gap + extra);     // the hole through the deck is 4.5
        cylinder(d = 3.25, h = 50, center = true);
    }
}

// --------------------------------------------------------------- test prints
// Cassette fit test: lay a cassette on it to check footprint, hub positions,
// brake/lamp holes and tape height before committing to the full deck.
module fit_test() {
    t = 1.6;
    w = fence_wall;
    xo = cas_w/2 + fence_clr + w;
    yo0 = y_rear - fence_clr - w;
    yo1 = y_front + 6;
    xi = cas_w/2 + fence_clr;
    difference() {
        union() {
            // frame + cross bars
            translate([0, 0, -t]) linear_extrude(t) difference() {
                translate([-xo, yo0]) square([2*xo, yo1 - yo0]);
                translate([-xo + 10, yo0 + 10]) square([2*xo - 20, yo1 - yo0 - 20]);
            }
            for (y = [0, datum_pads[0][1], datum_pads[2][1]]) translate([-xo, y - 5, -t]) cube([2*xo, 10, t]);
            translate([-6, yo0, -t]) cube([12, yo1 - yo0, t]);
            for (h = hubs) translate([h[0], h[1], -t]) cylinder(d = table_d + 8, h = t);
            translate([lamp_pos[0], lamp_pos[1], -t]) cylinder(d = lamp_post_d + 8, h = t);
            // datum pads + reference pins, and the lamp post (checks the Ø12 lamp hole)
            cassette_locators();
            lamp_post();
            // corner fences
            for (s = [-1, 1]) {
                translate([s > 0 ? xi : -xo, yo0, 0]) cube([w, 30, 6]);
                translate([s > 0 ? xi : -xo, y_front - 30, 0]) cube([w, 28, 6]);
                translate([s > 0 ? xi - 28 : -xo, yo0, 0]) cube([30, w, 6]);
            }
            // reel tables + spindles at the nominal hub positions
            for (h = hubs) translate([h[0], h[1], 0]) {
                cylinder(d = table_d, h = table_top_z);
                translate([0, 0, table_top_z]) spindle();
            }
            // tape height gauges at the tape exits
            for (e = [tape_exit_l, tape_exit_r]) translate([e[0] - 3, y_front + 1, -t])
                difference() {
                    cube([6, 4, t + tape_z + tape_w + 4]);
                    translate([-1, -1, t + tape_z]) cube([8, 2.5, tape_w]);
                }
        }
        // brake release hole: look through it with the cassette in place
        translate([brake_pos[0], brake_pos[1], 0]) cylinder(d = 4, h = 10, center = true);
    }
}

// One loose peg per size: a spindle on the end of a labelled handle, so it
// can be pushed into a hub on its own (turn the cassette upside down).
module gauge_peg(d) {
    difference() {
        hull() {
            cylinder(d = 14, h = 3);
            translate([30, 0, 0]) cylinder(d = 14, h = 3);
        }
        translate([20, 0, 3 - 0.6]) linear_extrude(1)
            text(str(d), size = 4.5, halign = "center", valign = "center");
    }
    translate([0, 0, 3]) {
        cylinder(d = d, h = 10);
        translate([0, 0, 10]) cylinder(d1 = d, d2 = d - 1.5, h = 1);
    }
}
gauge_start = 12.5;   // first set (8.0-12.0) all fitted loosely
gauge_step  = 0.5;
module hub_gauge() {
    for (i = [0 : 8]) translate([(i % 3) * 48, floor(i / 3) * 24, 0])
        gauge_peg(gauge_start + i*gauge_step);
}

// --------------------------------------------------------------- assembly
module tape_path() {
    pts = [tape_exit_l, [-88.5, 74], [-74.5, 122], [-68, 128.5], pads[0][0], pads[1][0],
           [70.6, 122.6], [68.5, 74], tape_exit_r];
    color("saddlebrown") for (i = [0 : len(pts) - 2])
        hull() {
            translate([pts[i][0], pts[i][1], tape_z]) cylinder(d = 0.3, h = tape_w, $fn = 6);
            translate([pts[i+1][0], pts[i+1][1], tape_z]) cylinder(d = 0.3, h = tape_w, $fn = 6);
        }
}

module assembly() {
    color("lightsteelblue") deck();
    if (deck_split) color("gainsboro") translate([0, 0, -deck_t - 6]) splice_bar();
    for (p = leg_pos) color("gainsboro") translate([p[0], p[1], -deck_t - leg_h]) leg();
    for (h = hubs) translate([h[0], h[1], 0]) {
        color("orange") hub_driver_world();
        color("dimgray") translate([-nema_w/2, -nema_w/2, -deck_t - motor_drop - nema_len]) cube([nema_w, nema_w, nema_len]);
        color("silver") translate([0, 0, -deck_t - motor_drop]) cylinder(d = nema_shaft_d, h = nema_shaft_len);
    }
    for (g = guides) translate([g[0], g[1], 0]) {
        color("orange") translate([0, 0, roller_base_z]) roller();
        color("yellow") translate([0, 0, roller_base_z - seat_h]) roller_seat();
        color("silver") translate([0, 0, roller_base_z - seat_h - shim_nom]) cylinder(d = 7, h = shim_nom);
    }
    translate([arm_roller[0], arm_roller[1], 0]) {
        color("orange") translate([0, 0, roller_base_z]) roller();
        color("yellow") translate([0, 0, roller_base_z + roller_len + seat_h]) mirror([0, 0, 1]) roller_seat();
        color("silver") translate([0, 0, roller_base_z + roller_len + seat_h]) cylinder(d = 7, h = shim_nom);
    }
    color("tomato") tension_arm_world();
    color("tomato") translate([arm_pivot[0], arm_pivot[1], as_cap_bot]) magnet_cap();
    color("gainsboro") as5600_bracket_world();
    color("white") translate([arm_pivot[0] - as_board/2, arm_pivot[1] - as_board/2, as_plate_top])
        cube([as_board, as_board, as_board_t]);
    color("black") translate([arm_pivot[0] - 2.5, arm_pivot[1] - 2.5, as_board_top]) cube([5, 5, as_chip_h]);
    for (i = [0 : len(pads) - 1]) {
        c = pad_centre(i);
        color("mediumseagreen") translate([c[0], c[1], 0]) rotate(pads[i][1]) pad_block();
    }
    tape_path();
    // spring hook screw + nut, and the spring
    color("silver") translate([arm_hook[0], arm_hook[1], arm_plate_z0 + 2 - m3_head_h]) {
        cylinder(d = m3_head_d, h = m3_head_h);
        cylinder(d = 3, h = 8);
        translate([0, 0, m3_head_h + arm_plate_t - 2]) cylinder(d = m3_nut_af/cos(30), h = m3_nut_h, $fn = 6);
    }
    color("gold") hull() for (p = [arm_hook, spring_post]) translate([p[0], p[1], spring_z + 2]) sphere(d = 4);
    for (x = [-75, 75]) color("violet")
        translate([x, y_rear + door_shell_depth, datum_z + cas_h]) door_wedge();
    // ghost cassette
    %translate([-cas_w/2, y_rear, datum_z]) cube([cas_w, cas_d, cas_h]);
}

// ------------------------------------------------------------------- select
// ---------- mains flex strain-relief clamp ----------
// Cable runs along Y. Cradle base at z = 0; it becomes part of the enclosure
// floor later, and prints on its own for a test fit.
module flex_channel(r, len) {
    rotate([90, 0, 0]) cylinder(r = r, h = len, center = true);
    for (s = [-1, 1]) translate([0, s*(len/2 - 1 + eps), 0])
        rotate([s*-90, 0, 0]) cylinder(r1 = r, r2 = r + 1.2, h = 1.2);   // flared ends
}
module flex_cradle() {
    difference() {
        translate([-clamp_w/2, -clamp_len/2, 0]) cube([clamp_w, clamp_len, clamp_cradle_h]);
        translate([0, 0, clamp_cradle_h + clamp_sink]) flex_channel(flex_d/2, clamp_len);
        for (sx = [-1, 1]) translate([sx*clamp_screw_x, 0, clamp_cradle_h - insert_h - 0.5 + eps]) insert_hole();
    }
}
// Saddle, drawn clamping face down at z = 0.
module flex_saddle() {
    difference() {
        translate([-clamp_w/2, -clamp_len/2, 0]) cube([clamp_w, clamp_len, clamp_saddle_t]);
        translate([0, 0, -clamp_sink]) flex_channel(flex_d/2, clamp_len);
        for (sx = [-1, 1]) translate([sx*clamp_screw_x, 0, 0]) {
            translate([0, 0, -1]) cylinder(d = m3_clear, h = clamp_saddle_t + 2);
            translate([0, 0, clamp_ear_t]) cylinder(d = m3_head_d + 0.7, h = clamp_saddle_t);   // head counterbore
        }
    }
    // grip ribs across the channel
    intersection() {
        translate([0, 0, -clamp_sink]) rotate([90, 0, 0]) difference() {
            cylinder(r = flex_d/2 + eps, h = clamp_len, center = true);
            cylinder(r = flex_d/2 - clamp_rib, h = clamp_len + 1, center = true);
        }
        for (y = [-6, 0, 6]) translate([-flex_d, y - 0.6, 0]) cube([2*flex_d, 1.2, flex_d]);
    }
}
module flex_clamp_print() {
    translate([-clamp_w/2 - 2, 0, 0]) flex_cradle();
    translate([clamp_w/2 + 2, 0, clamp_saddle_t]) mirror([0, 0, 1]) flex_saddle();
}

// ---------- electronics enclosure ----------
// Interior coordinates: see params.scad.
function psu_xy(uv) = [psu_pos[0] + psu_l - uv[0], psu_pos[1] + psu_w - uv[1]];   // PSU base frame -> box
barrier_y = psu_pos[1] + psu_w - barrier_v;
pillars = [[pillar_in, pillar_in], [encl_w - pillar_in, pillar_in],
           [pillar_in, encl_d - pillar_in], [encl_w - pillar_in, encl_d - pillar_in]];
strip_holes = [for (c = [0, 40]) for (e = [strip_hole_inset[1], strip_w - strip_hole_inset[1]])
               [strip_pos[0] + 2.54*(c + 1), strip_pos[1] + e]];
buck_mounts = [for (h = buck_holes) [buck_pos[0] + h[1], buck_pos[1] + h[0]]];
usb_x = strip_pos[0] + 2.54*(1 + 24.5);                  // opening centre as printed; the ESP32 (header holes 21 and 31) sits 1.27 right of it
usb_z = strip_standoff_h + 1.6 + esp_header_h + 1.6 + 1.6;
function hx(c) = strip_pos[0] + 2.54*(c + 1);                          // stripboard hole -> box
function hy(r) = strip_pos[1] + strip_w/2 + ((strip_rows - 1)/2 - r)*2.54;
esp_x0 = hx(19.5);  esp_y0 = hy(22) - esp_usb_over;                     // ESP32 J1 edge, USB edge
status_xy = [esp_x0 + esp_led[0], esp_y0 + esp_led[1]];

module rounded_slot(w, h, r) {   // in XZ, centred
    hull() for (sx = [-1, 1], sz = [-1, 1]) translate([sx*(w/2 - r), 0, sz*(h/2 - r)])
        rotate([90, 0, 0]) cylinder(r = r, h = 1, center = true);
}
// Hole for a GX16 socket, in YZ, axis along X. Double-D to match the flats on the
// socket's thread so it can't turn. Flats top and bottom: the top one is a short
// (~6 mm) bridge, so the hole prints in a vertical wall without support.
module gx_hole(len) {
    rotate([0, 90, 0]) linear_extrude(len) intersection() {
        circle(d = gx_hole_d);
        square([gx_hole_flat, gx_hole_d + 1], center = true);
    }
}
module enclosure() {
    W = encl_w; D = encl_d; H = encl_h; t = encl_t;
    difference() {
        union() {
            difference() {
                translate([-t, -t, -encl_floor]) cube([W + 2*t, D + 2*t, H + encl_floor]);
                cube([W, D, H + 1]);
            }
            for (p = pillars) translate([p[0], p[1], 0]) cylinder(d = pillar_d, h = H);
            for (p = strip_holes) translate([p[0], p[1], 0]) cylinder(d = 7, h = strip_standoff_h);
            for (p = buck_mounts) translate([p[0], p[1], 0]) cylinder(d = 7, h = buck_standoff_h);
            translate([cradle_pos[0], cradle_pos[1], 0]) flex_cradle();
            translate([-1, barrier_y - 1, 0]) cube([psu_pos[0] + 0.5, 2, H - 0.5]);   // mains barrier
        }
        for (p = pillars) translate([p[0], p[1], H - insert_h - 0.5]) insert_hole();
        for (p = strip_holes) translate([p[0], p[1], strip_standoff_h - 7 + eps]) insert_hole(7);   // M3x8 through the board goes 6.4 deep
        for (p = buck_mounts) translate([p[0], p[1], buck_standoff_h - 7 + eps]) insert_hole(7);
        for (h = psu_holes) translate([psu_xy(h)[0], psu_xy(h)[1], -encl_floor - 1])
            cylinder(d = m3_clear, h = encl_floor + 2);
        // mains flex, through the back wall in line with the clamp channel
        translate([cradle_pos[0], D - 1, clamp_cradle_h + clamp_sink]) rotate([-90, 0, 0])
            cylinder(d = flex_hole_d, h = t + 2);
        // ESP32 USB and encoder in the front wall
        translate([usb_x, -t/2, usb_z]) scale([1, t + 2, 1]) rounded_slot(usb_open[0], usb_open[1], 3);
        translate([enc_pos[0], 1, enc_pos[1]]) rotate([90, 0, 0]) cylinder(d = ky_panel_hole, h = t + 2);
        // deck cables: GX16 panel sockets in the left wall
        for (y = gx_y) translate([-t - 1, y, gx_z]) gx_hole(t + 2);
        // vents beside and behind the PSU, low and high (none on the mains side)
        for (y = [psu_pos[1] + 8 : 6 : D - 12], z = [5, H - 16])
            translate([W - 1, y, z]) cube([t + 2, vent_w, 10]);
        for (x = [psu_pos[0] + 16 : 6 : psu_pos[0] + psu_l - 6], z = [5, H - 16])
            translate([x, D - 1, z]) cube([vent_w, t + 2, 10]);
    }
}
module enclosure_lid_world() {
    difference() {
        translate([-encl_t, -encl_t, encl_h]) cube([encl_w + 2*encl_t, encl_d + 2*encl_t, lid_t]);
        for (p = pillars) translate([p[0], p[1], encl_h - 1]) cylinder(d = m3_clear, h = lid_t + 2);
        // vents over the drivers and ESP32 only, not over the PSU or mains wiring
        // (slots near the status window stop short of it)
        for (x = [52 : 5 : 112]) {
            near = abs(x + vent_w/2 - status_xy[0]) < status_hole_d/2 + vent_w/2 + 2;
            for (yr = near ? [[14, status_xy[1] - status_hole_d/2 - 2], [status_xy[1] + status_hole_d/2 + 2, 58]] : [[14, 58]])
                translate([x, yr[0], encl_h - 1]) cube([vent_w, yr[1] - yr[0], lid_t + 2]);
        }
        // status window over the ESP32's RGB LED
        translate([status_xy[0], status_xy[1], encl_h - 1]) cylinder(d = status_hole_d, h = lid_t + 2);
    }
}
module enclosure_lid() { translate([0, 0, encl_h + lid_t]) mirror([0, 0, 1]) enclosure_lid_world(); }

// Stand-ins for the bought parts, for checking fit.
module encl_parts() {
    // PSU: body, terminal block at the left end, terminals marked
    color("silver") translate([psu_pos[0] + 12, psu_pos[1], 0]) cube([psu_l - 12, psu_w, psu_h]);
    color("dimgray") translate([psu_pos[0], psu_pos[1] + 8, 0]) cube([12, psu_w - 16, 22]);
    for (i = [0 : 4]) let(p = psu_xy([psu_l - 5, psu_term_v[i]]))
        color(i < 3 ? "red" : "gold") translate([p[0], p[1], 22]) cylinder(d = 5, h = 2);
    // stripboard, ESP32, drivers, headers
    sz = strip_standoff_h;
    color("tan") translate([strip_pos[0], strip_pos[1], sz]) cube([strip_l, strip_w, 1.6]);
    color("black") translate([hx(19.5), hy(23.6), sz + 1.6]) cube([hx(30.5) - hx(19.5), hy(-2.5) - hy(23.6), esp_header_h]);
    // DevKitC-1 (63.65 mm with antenna), and its RGB LED
    color("darkslategray") translate([esp_x0, esp_y0, sz + 1.6 + esp_header_h]) cube([hx(30.5) - hx(19.5), esp_len, 5]);
    color("white") translate([status_xy[0], status_xy[1], sz + 1.6 + esp_header_h + 1.6]) cylinder(d = 3, h = 1);
    for (r0 = [4, 13]) color("purple") translate([hx(8.5), hy(r0 + 7.5), sz + 1.6])
        cube([hx(14.5) - hx(8.5), 20.3, 8.5 + 1.6 + 10]);
    color("white") translate([hx(38.5), hy(15.5), sz + 1.6]) cube([2.54, 15*2.54, 12]);
    // buck converter
    color("royalblue") translate([buck_pos[0], buck_pos[1], buck_standoff_h]) cube([buck_w, buck_l, buck_h]);
    // KY-040 behind the front wall (pins to the right)
    color("darkgreen") translate([enc_pos[0] - ky_shaft[0], 7, enc_pos[1] - ky_shaft[1]])
        cube([ky_l + ky_pins_out, 1.6, ky_w]);
    color("gray") translate([enc_pos[0], 7, enc_pos[1]]) rotate([90, 0, 0]) cylinder(d = 12, h = 7);
    // GX16 sockets: flange outside, hex nut and solder cups inside
    for (y = gx_y) translate([0, y, gx_z]) rotate([0, 90, 0]) {
        color("silver") translate([0, 0, -encl_t - 2]) cylinder(d = gx_flange_d, h = 2);
        color("silver") cylinder(d = gx_nut_af/cos(30), h = 2.5, $fn = 6);
        color("goldenrod") cylinder(d = 13, h = gx_depth - encl_t);
    }
    // flex
    color("white") translate([cradle_pos[0], cradle_pos[1] - 10, clamp_cradle_h + clamp_sink])
        rotate([-90, 0, 0]) cylinder(d = flex_d, h = encl_d - cradle_pos[1] + 30);
    translate([cradle_pos[0], cradle_pos[1], clamp_cradle_h + 0.6]) color("orange") flex_saddle();
}
module enclosure_assembly(lid = false) {
    color("lightsteelblue", 0.6) enclosure();
    encl_parts();
    if (lid) color("lightsteelblue", 0.4) enclosure_lid_world();
}

if      (part == "assembly")    assembly();
else if (part == "fit_test")    translate([0, 0, 1.6]) fit_test();
else if (part == "hub_gauge")   hub_gauge();
else if (part == "hub_driver")  hub_driver();
else if (part == "roller")      roller();
else if (part == "door_wedge")  for (x = [-16, 16]) translate([x, 0, 0]) rotate(90) door_wedge();
else if (part == "roller_seat")for (i = [0 : 3]) translate([i*11, 0, 0]) roller_seat();
else if (part == "pad_block")   pad_block();
else if (part == "pad_clamp")   pad_clamp();
else if (part == "tension_arm") tension_arm();
else if (part == "magnet_cap")  magnet_cap();
else if (part == "as5600_bracket") as5600_bracket();
else if (part == "deck")        translate([0, 0, deck_t]) deck();
else if (part == "deck_left")   translate([0, 0, deck_t]) deck_half(-1);
else if (part == "deck_right")  translate([0, 0, deck_t]) deck_half(1);
else if (part == "splice_bar")  splice_bar();
else if (part == "leg")         leg();
else if (part == "spacer")      spacer();
else if (part == "pivot_tube")  for (i = [0 : 3]) translate([i*12, 0, 0]) pivot_tube(pivot_tube_extra[i]);   // shortest on the left
else if (part == "flex_clamp")  flex_clamp_print();
else if (part == "enclosure")   translate([0, 0, encl_floor]) enclosure();
else if (part == "enclosure_lid") enclosure_lid();
else if (part == "enclosure_assembly") enclosure_assembly();
