#include "flipper_wedge_speaker.h"
#include "../flipper_wedge.h"

#define NOTE_INPUT 587.33f

void flipper_wedge_play_input_sound(void* context) {
    FlipperWedge* app = context;
    UNUSED(app);
    float volume = 1.0f;
    if(furi_hal_speaker_is_mine() || furi_hal_speaker_acquire(30)) {
        furi_hal_speaker_start(NOTE_INPUT, volume);
    }
}

void flipper_wedge_stop_all_sound(void* context) {
    FlipperWedge* app = context;
    UNUSED(app);
    if(furi_hal_speaker_is_mine()) {
        furi_hal_speaker_stop();
        furi_hal_speaker_release();
    }
}

// The notes of the firmware's sequence_success, which the built-in NFC app
// plays on a successful read, without its vibration, LED and backlight:
// Wedge controls those separately (Vibration setting, LED helper).
// Played through the notification service rather than the speaker HAL so it
// follows the Flipper's own Volume and Stealth Mode settings.
static const NotificationSequence sequence_scan_beep = {
    &message_note_c5,
    &message_delay_50,
    &message_note_e5,
    &message_delay_50,
    &message_note_g5,
    &message_delay_50,
    &message_note_c6,
    &message_delay_50,
    &message_sound_off,
    NULL,
};

void flipper_wedge_play_scan_sound(void* context) {
    FlipperWedge* app = context;
    if(!app->sound_enabled) return;
    notification_message(app->notification, &sequence_scan_beep);
}
