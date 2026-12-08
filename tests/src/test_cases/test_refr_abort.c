#if LV_BUILD_TEST
#include "../lvgl.h"
#include "unity/unity.h"

void setUp(void)
{
}

void tearDown(void)
{
}

typedef struct {
    lv_display_t * display;
    unsigned draws;
    unsigned flushes;
    unsigned failures;
    const uint8_t * first_buffer;
} refresh_state_t;

static void fail_draw(lv_event_t * event)
{
    refresh_state_t * state = lv_event_get_user_data(event);
    state->draws++;
    if(state->failures) {
        state->failures--;
        lv_display_refr_abort(state->display);
    }
}

static void count_flush(lv_display_t * display, const lv_area_t * area, uint8_t * pixels)
{
    LV_UNUSED(area);
    refresh_state_t * state = lv_display_get_user_data(display);
    TEST_ASSERT_EQUAL_PTR(state->first_buffer, pixels);
    state->flushes++;
    lv_display_flush_ready(display);
}

static void refresh_after_failure(bool double_buffered, unsigned failures)
{
    lv_display_t * previous = lv_display_get_default();
    lv_display_t * display = lv_display_create(8, 8);
    lv_draw_buf_t * first = lv_draw_buf_create(8, 8, LV_COLOR_FORMAT_RGB565, LV_STRIDE_AUTO);
    lv_draw_buf_t * second = double_buffered ? lv_draw_buf_dup(first) : NULL;
    TEST_ASSERT_NOT_NULL(display);
    TEST_ASSERT_NOT_NULL(first);
    if(double_buffered) TEST_ASSERT_NOT_NULL(second);
    refresh_state_t state = {display, 0, 0, failures, first->data};
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
    lv_display_set_draw_buffers(display, first, second);
    lv_display_set_render_mode(display, double_buffered ? LV_DISPLAY_RENDER_MODE_DIRECT : LV_DISPLAY_RENDER_MODE_FULL);
    lv_display_set_flush_cb(display, count_flush);
    lv_display_set_user_data(display, &state);
    lv_display_delete_refr_timer(display);
    lv_obj_add_event_cb(lv_display_get_screen_active(display), fail_draw, LV_EVENT_DRAW_MAIN, &state);
    lv_refr_now(display);
    TEST_ASSERT_EQUAL_UINT(2, state.draws);
    TEST_ASSERT_EQUAL_UINT(failures == 1 ? 1 : 0, state.flushes);
    if(failures == 2) {
        lv_refr_now(display);
        TEST_ASSERT_EQUAL_UINT(3, state.draws);
        TEST_ASSERT_EQUAL_UINT(1, state.flushes);
    }
    lv_display_delete(display);
    lv_draw_buf_destroy(first);
    if(second) lv_draw_buf_destroy(second);
    lv_display_set_default(previous);
}

void test_refr_abort_full(void)
{
    refresh_after_failure(false, 1);
}

void test_refr_abort_direct_double_buffer(void)
{
    refresh_after_failure(true, 1);
}

void test_refr_abort_retry_is_bounded(void)
{
    refresh_after_failure(true, 2);
}

static void delete_after_failure(lv_event_t * event)
{
    bool * deleted = lv_event_get_user_data(event);
    *deleted = true;
    lv_display_delete(lv_event_get_target(event));
}

void test_refr_abort_deleted_display(void)
{
    lv_display_t * previous = lv_display_get_default();
    lv_display_t * display = lv_display_create(8, 8);
    lv_draw_buf_t * buffer = lv_draw_buf_create(8, 8, LV_COLOR_FORMAT_RGB565, LV_STRIDE_AUTO);
    TEST_ASSERT_NOT_NULL(display);
    TEST_ASSERT_NOT_NULL(buffer);
    refresh_state_t state = {display, 0, 0, 1, buffer->data};
    bool deleted = false;
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
    lv_display_set_draw_buffers(display, buffer, NULL);
    lv_display_set_render_mode(display, LV_DISPLAY_RENDER_MODE_FULL);
    lv_display_set_flush_cb(display, count_flush);
    lv_display_set_user_data(display, &state);
    lv_obj_add_event_cb(lv_display_get_screen_active(display), fail_draw, LV_EVENT_DRAW_MAIN, &state);
    lv_display_add_event_cb(display, delete_after_failure, LV_EVENT_REFR_READY, &deleted);
    lv_refr_now(display);
    TEST_ASSERT_TRUE(deleted);
    TEST_ASSERT_EQUAL_UINT(1, state.draws);
    TEST_ASSERT_EQUAL_UINT(0, state.flushes);
    lv_draw_buf_destroy(buffer);
    lv_display_set_default(previous);
}
#endif
