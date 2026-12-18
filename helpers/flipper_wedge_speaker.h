#define NOTE_INPUT 587.33f

void flipper_wedge_play_input_sound(void* context);
void flipper_wedge_stop_all_sound(void* context);

/** Beep for a successful scan, if the Sound setting is on */
void flipper_wedge_play_scan_sound(void* context);
