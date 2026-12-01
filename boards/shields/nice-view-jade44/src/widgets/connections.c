#include <zephyr/kernel.h>

#include <util.h>
#include <widgets/connections.h>

LV_IMAGE_DECLARE(frown);
LV_IMAGE_DECLARE(smile);

void draw_connections(lv_obj_t *conn_image, const struct conn_state *state) {
    lv_image_set_src(conn_image, state->is_connected ? &smile : &frown);
    /* Eventually I think I'd like to do a poster on the wall or a picture on the desk to show
     * which connection is active.
     */
}

struct conn_state conn_get_state(const zmk_event_t *event) {
    return (struct conn_state) {
        .active_index = zmk_ble_active_profile_index(),
        .is_bonded = !zmk_ble_active_profile_is_open(),
        .is_connected = zmk_ble_active_profile_is_connected(),
        .selected_endpoint = zmk_endpoint_get_selected(),
    };
}
