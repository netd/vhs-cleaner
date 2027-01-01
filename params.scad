// =====================================================================
//  VHS mould-cleaner — shared parameters
//  Units: mm.  Origin: midpoint between the two reel hubs, z = 0 is the
//  deck top surface (= underside of the cassette).  +Y points out of the
//  cassette's door side (the tape loop is pulled out towards +Y).
//
//  Anything tagged VERIFY is a nominal/estimated value. Measure your
//  cassettes and update before printing the full deck.
// =====================================================================

$fn = 64;
eps = 0.01;

// ---------- printer ----------
bed        = 220;   // square printable area
bed_margin = 10;    // keep this much clear for skirt/brim

// ---------- printer fit tuning ----------
clr   = 0.25;   // general clearance on printed fits
press = 0.10;   // extra diameter on bearing pockets (raise if too tight); confirmed with 623ZZ in a PLA roller

// ---------- VHS cassette — IEC 60774-1:1994 figures 1-5 ----------
// Viewed from above, door (front) towards +Y, supply reel on the left (-X).
// IEC references everything to a "front datum" line 7 mm behind the door
// face and to the datum plane (the 4 reference pads on the underside).
cas_w = 188;              // fig 1
cas_d = 104;              // fig 1: 97 + 7 (front cover)
cas_h = 25;

hub_spacing   = 92;       // fig 2 / fig 4: 92 +/-0.2
datum_front_y = 49;       // fig 2: front datum line is 49 in front of the hub centres
hub_from_rear = 97 - 49;  // fig 2: rear edge 97 behind the front datum
hub_hole_d    = 34;       // fig 2: reel drive openings

// Datum plane: the cassette sits on 4 pads; 2 pins locate it (as in a VCR).
datum_z   = 1.5;          // height of our support pads above the deck top
datum_pads = [[ 68, 49], [-31, 49], [ 66, -37], [-66, -37]];   // fig 2 (Ø8 datum areas)
ref_pin_round = [ 68, 49];   // fig 2 note 1: Ø4 +0.1/+0.05 reference hole
ref_pin_slot  = [-31, 49];   // fig 2 note 1: elongated reference hole
ref_pin_d = 3.85;
ref_pin_h = 3;

// Reel hub (fig 5: bore Ø14 +0.1, wall Ø18.2, 9 teeth, gaps 3 +0.4/+0.1; measured 3.14)
hub_tip_d     = 14.0;
hub_wall_d    = 18.2;
spindle_d     = hub_tip_d - 0.3;          // core clears the tooth tips
hub_teeth     = 9;
hub_gap_w     = 3.14;     // measured gap between teeth
spindle_keys  = 3;        // one key in every third gap (IEC spindle has 3 keys at 120°)
key_w         = hub_gap_w - 0.45;
key_h         = (hub_wall_d - 0.6 - spindle_d) / 2;   // reaches to 0.3 mm short of the wall
spindle_len   = 12;       // fig 5 spindle is 13.5 tall overall
table_d       = 28;       // fig 5 reel table is Ø30; must pass the Ø34 opening
table_top_z   = datum_z + 2;   // fig 4: reel base 2 (+0.8/-0.5) above the datum plane

brake_pos  = [0, datum_front_y - 74];    // fig 2 note 4: Ø7 unlocking hole, 74 behind front datum
lamp_pos   = [0, datum_front_y - 18];    // fig 2 note 2: Ø12 lamp hole, 18 behind front datum
lamp_hole_d = 12;
lamp_post_d = 10.5;       // our LED post rises into the lamp hole
lamp_top_z  = datum_z + 15;   // fig 3: lamp height window 13.5-16.5

tape_w      = 12.65;      // 1/2" tape
tape_z      = datum_z + 12 - tape_w/2;   // fig 4: tape centre 12 above the datum plane
// fig 3: tape guide posts at the front corners — the opening is NOT symmetric
tape_exit_l = [-86, 53];  // supply side
tape_exit_r = [ 57, 53];  // take-up side
// fig 2/3: end-sensor light path leaves through the side walls 6.9 behind the
// front datum, at tape-centre height, angled 7° from the lamp.
sensor_y    = datum_front_y - 6.9;
sensor_angle = 7;
sensor_d    = 3.2;        // SFH 309 FA, measured 3.0

// Door (front cover), measured with it held fully open: it stands up over the
// front of the shell. Two door_wedge blocks push into the gap between the
// shell top and the open door and hold it there.
door_shell_depth = 101.74;  // rear face -> front of shell, door open (measured)
door_edge_h      = 14.9;    // free edge above the cassette top (measured)
wedge_h = 13.8;             // fits the gap under the open door
wedge_d = 17;               // front to back
wedge_w = 20;
wedge_tab = 8;              // pull tab sticking out of the front face

// ---------- derived cassette geometry ----------
y_rear  = -hub_from_rear;
y_front = cas_d - hub_from_rear;
tape_cz = tape_z + tape_w/2;        // tape centre-line height

// ---------- hardware ----------
m3_clear  = 3.4;
m3_head_d = 5.8;  m3_head_h = 3.2;
m3_nut_af = 5.5;  m3_nut_h  = 2.4;
// M3 x 5 long x 4.2 OD heat-set inserts. Hole is ~0.2 under the knurl OD;
// raise insert_d to 4.1 if inserts crack the part, lower to 3.9 if they pull out.
insert_d  = 4.0;  insert_h  = 5.0;   // confirmed in a PLA test leg

brg_id = 3; brg_od = 10; brg_w = 4; // 623ZZ (change if you use 624/625 etc.)
brg_inner_ring_d = 4.6;             // contact ring that touches inner race only

magnet_d = 4; magnet_h = 2;         // diametric magnet for AS5600 (the one supplied with the board, measured)
magnet_cap_h = 8;
cap_wall = 1.5;                     // cap material above the nut: the nut pulls this up against the washer
pivot_drop = 1.6;                   // pivot bolt head sunk this much deeper in the arm, so the bolt reaches through the trapped nut

// ---------- AS5600 board (measured 23.10 x 23.54) ----------
as_board   = 23.6;     // bracket plate covers the larger side
as_hole_sp = 15.6;   // measured: 19.6 outside-to-outside, Ø3.98 holes
as_board_t = 1.6;
as_chip_h  = 1.5;    // SOIC-8 body height above the board
as_gap     = 1.5;    // magnet face -> chip top (AS5600 wants ~0.5-3 mm); washers under the board reduce it
as_pillar_off = 13;  // bracket pillars, +/- Y from the pivot
as_plate_t = 6;

// ---------- motors (NEMA 17) ----------
nema_w = 42.3; nema_hole = 31; nema_len = 40.9;   // measured body, excluding the boss
nema_boss_d = 22; nema_boss_h = 2;                // boss height measured
nema_shaft_d = 5; nema_flat = 0.5;
nema_shaft_len = 2 + 21.8;          // from the motor face: boss + measured shaft above the boss
nema_flat_len = 17;                 // measured, running down from the shaft tip
driver_screw_z = 8;                 // set-screw centre above the hub driver's underside: on the flat
motor_drop = 13.5;                  // printed spacers between deck and motor face
                                    // (sized so M3x20 screws get ~3.7 mm thread in the motor)

// ---------- deck ----------
deck_t     = 6;
fence_wall = 3;
fence_h    = 8;
fence_clr  = 1.0;   // coarse guide only; the reference pins do the locating
deck_x  = cas_w/2 + fence_clr + fence_wall;   // half-width
deck_y0 = y_rear - fence_clr - fence_wall;
deck_y1 = 146;                      // room for the spring post in front of the arm
leg_h   = 62;                       // must exceed motor_drop + nema_len
// deck prints in one piece if it fits the bed, otherwise as two halves + splice bar
deck_split = (2*deck_x > bed - bed_margin) || (deck_y1 - deck_y0 > bed - bed_margin);

// ---------- tape path ----------
flange_t  = 1.2;                    // roller flange thickness
flange_h  = 2.0;                    // roller flange height above roller surface
roller_od = brg_od + 3;
roller_len    = tape_w + 0.5 + 2*flange_t + flange_h;
roller_base_z = tape_cz - flange_t - (tape_w + 0.5)/2;

// Roller height adjustment: every roller sits on a printed roller_seat (a Ø8
// disc with a nub that touches only the bearing's inner ring) on a stack of
// M3 washers. shim_n washers give nominal height; add/remove to move the
// roller up/down by shim_t each (0-6 washers = +/-1.5 mm).
shim_t  = 0.5;                      // DIN 125 M3 washer
shim_n  = 3;
shim_nom = shim_n * shim_t;
seat_t  = 1.0;                      // seat disc
seat_h  = seat_t + 0.5;             // disc + inner-ring nub

guides = [[-82, 74], [66, 118], [62, 74]];   // fixed guide rollers G1, G3, G2

arm_pivot = [-90, 104];
arm_vec   = [22, 18];               // pivot -> tension roller
arm_boss_h = 8;
arm_boss_d = brg_od + 4;
arm_plate_z0 = roller_base_z + roller_len + seat_h + shim_nom;   // seat + washers between roller and arm
arm_plate_t  = 4;
// Extension spring (measured): 0.4 wire, ~4 OD, 3.2 ID hook loops, 13.13 body
// between the loop bases. Arm end: M3x8 up through the arm plate, nut on top,
// loop over the shank. Deck end: printed pin on a post. Tension is set in the
// firmware (how far the arm is allowed to deflect), so the post is fixed; it
// only has to give some preload with the arm resting on the end stop.
spring_body    = 13.13;
spring_loop_id = 3.2;
spring_wire    = 0.4;
spring_pin_d   = 2.6;               // printed pin on the deck post
arm_hook_frac  = 0.7;               // hook position along pivot -> roller
spring_dir     = 100;               // direction of pull from the arm hook, degrees
spring_preload = 1.5;               // stretch with the arm on its end stop
// Slack end stop: the spring rotates the arm anticlockwise (seen from above)
// until the arm plate rests against this post. It sits arm_stop_deg past the
// drawn working position, so 'cal slack' is always taken at the same place.
arm_stop_deg = 10;
arm_stop_r   = 16;                  // pivot -> post centre
arm_stop_d   = 7;

// PEC pad blocks: [contact point (x,y), facing angle]  0 = faces +Y, 180 = faces -Y
pads = [ [[-14, 127], 0],
         [[ 24, 112], 180] ];
pad_r    = 6;                       // nose radius the pad wraps around
pad_body = 16;                      // nose centre -> back face
pad_h    = tape_z + tape_w + 3;
pad_holes_local = [[0, -4], [0, -12]];   // mount inserts, relative to nose centre
pad_slot = 8;                       // adjustment travel of pad mounts

// ---------- joining ----------
splice_ys = [-36, 60, 125];
splice_w  = 24;

// ---------- electronics enclosure ----------
psu_l = 110.6;   // measured, left-right seen from above
psu_w = 77.87;   // measured, top-bottom seen from above
psu_h = 36.3;    // measured
// Seen from above, terminals along the right-hand short edge, top to bottom:
// V+, V-, earth, N, L (L nearest the bottom). V-adjust trimmer + LED above the strip.
// Perforated top cover, no fan: needs vents above and to the sides.
// Base mounting holes: 3 x M3 tapped (2.5 mm), measured. Coordinates are hole
// centres seen from UNDERNEATH, with the terminals still on the right (the PSU
// was flipped top-to-bottom), from the left edge and the top edge of that view.
// The base view's top edge is the L/N/earth end of the terminal strip.
psu_holes = [[43.0, 25.0], [79.0, 25.0], [43.0, 53.0]];   // 36.0 and 28.0 apart
psu_screw = 3;
flex_d = 6.82;   // mains flex outer diameter, measured
// Printed strain-relief clamp for the mains flex: a cradle (part of the
// enclosure floor, heat-set inserts) and a saddle screwed down over the sheath
// with 2 x M3x8. Each half's channel is 0.75 shallower than half the flex, so
// the sheath is squeezed by up to 1.5 mm, and the saddle has grip ribs. Tighten
// until the flex can't be pulled through; the halves needn't meet.
clamp_len     = 20;                 // along the cable
clamp_sink    = 0.75;               // per half
clamp_rib     = 0.5;
clamp_screw_x = flex_d/2 + 4;       // screw centres either side of the cable
clamp_w       = 2*(clamp_screw_x + 4);
clamp_cradle_h = insert_h + 1;
clamp_ear_t   = 3;                  // saddle at the screws (M3x8: ~4.5 mm in the insert)
clamp_saddle_t = 2 + flex_d/2 - clamp_sink;
flex_hole_d   = flex_d + 0.6;       // hole in the enclosure wall
// No mains switch on the unit: switched at the wall socket.
// LM2596 buck converter module (measured). Hole centres from the board's
// lower-left corner, seen from underneath with IN+/IN- on the right (as
// photographed): one hole by IN+ (top right), one by OUT- (bottom left).
buck_l = 43.53;  buck_w = 21.14;
buck_h = 12.54;            // tallest part above the board's underside
buck_hole_d = 3.32;        // M3 clearance
buck_holes = [[6.66, 2.56], [43.53 - 6.66, 21.14 - 2.66]];   // 30.2 x 15.9 apart
// KY-040 encoder module (board measured; shaft position estimated from a photo).
// Seen from the shaft side, header pins on the right pointing right (right-angle).
ky_l = 26.37;  ky_w = 18.92;
ky_shaft = [11.3, 11.6];   // from the board's lower-left corner, estimated
ky_pins_out = 6;           // right-angle header pins past the board edge, estimated
ky_thread_d = 6.75;        // M7 bushing (measured)
ky_thread_len = 6.16;      // above the encoder body (measured)
ky_shaft_len = 12.9;       // beyond the thread (measured); no anti-rotation tab
ky_panel_t = 3.0;          // wall at the encoder: 6.16 thread - 2.5 nut+washer, ~0.7 spare
ky_panel_hole = 7.2;
// Controller stripboard (electronics/stripboard.py): 24 strips x 41 holes,
// cut through the next hole line at each end. M3 screws go through notches in the long
// edges, half a hole pitch outside the first and last strips.
strip_w = 64.25;
strip_l = 42 * 2.54;
strip_rows = 24;
strip_hole_inset = [2.54, (64.25 - 24*2.54)/2];   // standoff centres from the edges (60.96 mm apart)

// ---------- enclosure ----------
// A separate box for the PSU and controller. Interior origin: inner front-left
// corner, z = 0 on the floor's top face. +Y is towards the back.
//   back:  PSU (terminals at its left end), mains flex in through the back wall
//   left:  wiring zone; a barrier splits mains (behind) from 24 V (in front)
//   front: buck converter (left) and stripboard (right), ESP32 USB at the front wall
encl_w = 148;  encl_d = 162;  encl_h = 50;    // inside
encl_t = 3;                                    // walls (= ky_panel_t)
encl_floor = 3;  lid_t = 3;
pillar_d = 8;  pillar_in = 3.5;                // lid-screw pillars, merged into the corners
// PSU footprint corner nearest the front-left; turned so its terminals face left,
// with V+ at the front end of the strip and L at the back.
psu_pos = [26, encl_d - 4 - psu_w];
// Terminal centres along the strip, measured from the PSU's long edge nearest L
// (L, N, earth, V-, V+). Earth and V- measured; the others estimated from the photo.
psu_term_v = [20.9, 28.9, 36.0, 45.4, 54.1];   // earth and V- measured
barrier_v  = (psu_term_v[2] + psu_term_v[3]) / 2;   // between earth and V-
strip_pos = [30, 2];  strip_standoff_h = 5;    // board's front-left corner
buck_pos  = [3, 12];  buck_standoff_h  = 6;    // OUT end at the front
cradle_pos = [13.5, encl_d - 27];              // flex clamp, cable along Y
esp_header_h = 8.5 + 2.5;                      // female header + ESP's male header plastic
esp_len = 63.65;                               // DevKitC-1 measured: 57 board + antenna
esp_usb_over = 3.5;                            // USB edge to the last pin row's centre (estimated)
esp_led = [9.1, 18.5];                         // RGB LED centre: from the J1 long edge, from the USB edge
status_hole_d = 6;                             // lid window over the RGB LED
usb_open = [30, 15];                           // front-wall opening for the ESP32's USB ports
enc_pos  = [118, 38];                          // KY-040 shaft, x and z on the front wall
// Deck cables: GX16 panel sockets in the left wall, in front of the mains barrier.
// Measured (GX16-4 and -8 the same): thread 15.53 OD x 7.48 long, flange 18.04,
// hex back nut 18.82 (taken as across flats: 21.7 across corners), flange to
// solder-cup tips 14.
gx_thread_d = 15.53;  gx_flange_d = 18.04;  gx_nut_af = 18.82;  gx_depth = 14;
gx_flat = 14.61;                               // across the two unthreaded sides of the thread
gx_hole_d = gx_thread_d + 0.5;  gx_hole_flat = gx_flat + 0.3;
gx_z = 34;                                     // centre height: nut clears the buck below, lid above
gx_y = [22, 50, 78];                           // take-up motor, supply motor, sensors (front to back)
vent_w = 2.2;                                  // slot width (keeps fingers and wires out)
