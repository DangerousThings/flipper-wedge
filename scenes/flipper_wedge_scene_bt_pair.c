#include "../flipper_wedge.h"
#include <gui/elements.h>

static void flipper_wedge_scene_bt_pair_button_callback(
    GuiButtonType result,
    InputType type,
    void* context) {
    FlipperWedge* app = context;
    if(result == GuiButtonTypeLeft && type == InputTypeShort) {
        view_dispatcher_send_custom_event(
            app->view_dispatcher, FlipperWedgeCustomEventBtForgetPairing);
    }
}

static void flipper_wedge_scene_bt_pair_rebuild_widget(FlipperWedge* app, Widget* widget) {
    widget_reset(widget);

    // Title
    widget_add_string_element(
        widget,
        64,
        2,
        AlignCenter,
        AlignTop,
        FontPrimary,
        "Bluetooth Pairing");

    // Instructions
    widget_add_string_element(
        widget,
        4,
        15,
        AlignLeft,
        AlignTop,
        FontSecondary,
        "1. Open Bluetooth settings");
    widget_add_string_element(
        widget,
        4,
        24,
        AlignLeft,
        AlignTop,
        FontSecondary,
        "   on your device");

    // The HID profile advertises as "HID <flipper name>"
    char select_text[40];
    snprintf(
        select_text, sizeof(select_text), "2. Select 'HID %s'", furi_hal_version_get_name_ptr());
    widget_add_string_element(
        widget,
        4,
        33,
        AlignLeft,
        AlignTop,
        FontSecondary,
        select_text);

    // Connection status
    bool bt_connected = flipper_wedge_hid_is_bt_connected(flipper_wedge_get_hid(app));
    widget_add_string_element(
        widget,
        4,
        42,
        AlignLeft,
        AlignTop,
        FontSecondary,
        bt_connected ? "Status: Connected!" : "Status: Waiting...");

    // Forget stored pairings (recovery when a host connects but receives nothing)
    widget_add_button_element(
        widget, GuiButtonTypeLeft, "Forget", flipper_wedge_scene_bt_pair_button_callback, app);
}

static void flipper_wedge_scene_bt_pair_forget(FlipperWedge* app) {
    DialogMessage* message = dialog_message_alloc();
    dialog_message_set_header(message, "Forget Pairing?", 64, 0, AlignCenter, AlignTop);
    dialog_message_set_text(
        message,
        "Also remove this Flipper\nfrom your computer's\nBluetooth settings.",
        64,
        14,
        AlignCenter,
        AlignTop);
    dialog_message_set_buttons(message, "Cancel", NULL, "Forget");
    DialogMessageButton result = dialog_message_show(app->dialogs, message);
    dialog_message_free(message);

    if(result != DialogMessageButtonRight) return;

    bool forgotten = flipper_wedge_hid_forget_ble_pairing(flipper_wedge_get_hid(app));

    message = dialog_message_alloc();
    dialog_message_set_header(
        message, forgotten ? "Pairing Forgotten" : "Not Forgotten", 64, 0, AlignCenter, AlignTop);
    dialog_message_set_text(
        message,
        forgotten ? "Pair again from your\ncomputer's Bluetooth\nsettings." :
                    "Bluetooth output is\nnot active.",
        64,
        14,
        AlignCenter,
        AlignTop);
    dialog_message_set_buttons(message, NULL, "OK", NULL);
    dialog_message_show(app->dialogs, message);
    dialog_message_free(message);
}

void flipper_wedge_scene_bt_pair_on_enter(void* context) {
    FlipperWedge* app = context;

    // Keep display backlight on while pairing
    notification_message(app->notification, &sequence_display_backlight_enforce_on);

    flipper_wedge_scene_bt_pair_rebuild_widget(app, app->widget);
    view_dispatcher_switch_to_view(app->view_dispatcher, FlipperWedgeViewIdBtPair);
}

bool flipper_wedge_scene_bt_pair_on_event(void* context, SceneManagerEvent event) {
    FlipperWedge* app = context;
    bool consumed = false;

    if(event.type == SceneManagerEventTypeCustom &&
       event.event == FlipperWedgeCustomEventBtForgetPairing) {
        flipper_wedge_scene_bt_pair_forget(app);
        consumed = true;
    } else if(event.type == SceneManagerEventTypeTick) {
        // Update widget on tick to show connection status changes
        flipper_wedge_scene_bt_pair_rebuild_widget(app, app->widget);
        consumed = true;
    }

    return consumed;
}

void flipper_wedge_scene_bt_pair_on_exit(void* context) {
    FlipperWedge* app = context;

    // Only clear the widget: its view stays registered until the app exits
    widget_reset(app->widget);

    // Return backlight to auto mode
    notification_message(app->notification, &sequence_display_backlight_enforce_auto);
}
