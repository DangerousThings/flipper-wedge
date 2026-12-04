#include "../flipper_wedge.h"
#include <gui/elements.h>

static void flipper_wedge_scene_bt_pair_rebuild_widget(FlipperWedge* app, Widget* widget) {
    widget_reset(widget);

    // Title
    widget_add_string_element(
        widget,
        64,
        4,
        AlignCenter,
        AlignTop,
        FontPrimary,
        "Bluetooth Pairing");

    // Instructions
    widget_add_string_element(
        widget,
        4,
        18,
        AlignLeft,
        AlignTop,
        FontSecondary,
        "1. Open Bluetooth settings");
    widget_add_string_element(
        widget,
        4,
        28,
        AlignLeft,
        AlignTop,
        FontSecondary,
        "   on your device");
    widget_add_string_element(
        widget,
        4,
        38,
        AlignLeft,
        AlignTop,
        FontSecondary,
        "2. Select 'HID-[name]'");

    // Connection status
    bool bt_connected = flipper_wedge_hid_is_bt_connected(flipper_wedge_get_hid(app));
    if(bt_connected) {
        widget_add_string_element(
            widget,
            4,
            52,
            AlignLeft,
            AlignTop,
            FontSecondary,
            "Status: Connected!");
    } else {
        widget_add_string_element(
            widget,
            4,
            52,
            AlignLeft,
            AlignTop,
            FontSecondary,
            "Status: Waiting...");
    }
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

    if(event.type == SceneManagerEventTypeTick) {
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
