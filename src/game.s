.intel_syntax noprefix
.text
start_of_game:
.include "src/00_input.s"
.include "src/01_beam_and_input.s"
.include "src/02_startup.s"
.include "src/03_render.s"
.include "src/04_configuration.s"
.include "src/05_hud_and_lift.s"
.include "src/06_laser_effects.s"
.include "src/07_powers.s"
.include "src/08_combat.s"
.include "src/09_time_and_strength.s"
.include "src/10_flight.s"
.include "src/11_lasers.s"
.include "src/12_bullets.s"
.include "src/13_main.s"
