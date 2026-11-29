#include <stdio.h>
#include <string.h>
#include <math.h>

#include "constants.h"
#include "core/board.h"
#include "core/game.h"
#include "core/game_params.h"
#include "ia/ia.h"
#include "core/player.h"
#include "core/tile.h"
#include "core/types.h"
#include "ui/sdl_display.h"
#include "ui/debug_display.h"
#include "ui/game_control.h"


int main(int argc, char *argv[]) {
  Settings s = initialize_params(argc, argv);
  srand(s.seed);
  print_settings(s);

  if (strcmp(s.display_mode, "debug") == 0) {
    play_debug(s);
  } else if (strcmp(s.display_mode, "cli") == 0) {
      play_cli(s);
  } else {
    play_sdl(s);
  }
  return 0;
}
