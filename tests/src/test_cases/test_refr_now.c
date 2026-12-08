#if LV_BUILD_TEST
#include "../lvgl.h"
#include "unity/unity.h"

void setUp(void)
{
}

void tearDown(void)
{
}

static void count_flush(lv_display_t * disp, const lv_area_t * area, uint8_t * pixels)
{
    LV_UNUSED(area);
    LV_UNUSED(pixels);
    unsigned * count = lv_display_get_user_data(disp);
    (*count)++;
    lv_display_flush_ready(disp);
}

static void refresh_without_timer(bool all)
{
    lv_display_t * previous = lv_display_get_default();
    lv_display_t * displays[2];
    lv_draw_buf_t * buffers[2];
    unsigned flushes[2] = {0};
    for(unsigned i = 0; i < 2; i++) {
        displays[i] = lv_display_create(8, 8);
        buffers[i] = lv_draw_buf_create(8, 8, LV_COLOR_FORMAT_RGB565, LV_STRIDE_AUTO);
        TEST_ASSERT_NOT_NULL(displays[i]);
        TEST_ASSERT_NOT_NULL(buffers[i]);
        lv_display_set_color_format(displays[i], LV_COLOR_FORMAT_RGB565);
        lv_display_set_draw_buffers(displays[i], buffers[i], NULL);
        lv_display_set_render_mode(displays[i], LV_DISPLAY_RENDER_MODE_FULL);
        lv_display_set_flush_cb(displays[i], count_flush);
        lv_display_set_user_data(displays[i], &flushes[i]);
        lv_display_delete_refr_timer(displays[i]);
    }
    lv_display_set_default(displays[0]);
    lv_refr_now(all ? NULL : displays[1]);
    TEST_ASSERT_EQUAL_UINT(all ? 1 : 0, flushes[0]);
    TEST_ASSERT_EQUAL_UINT(1, flushes[1]);
    TEST_ASSERT_EQUAL_PTR(displays[0], lv_display_get_default());
    for(unsigned i = 0; i < 2; i++) {
        TEST_ASSERT_NULL(lv_display_get_refr_timer(displays[i]));
        lv_display_delete(displays[i]);
        lv_draw_buf_destroy(buffers[i]);
    }
    lv_display_set_default(previous);
}

void test_refr_now_without_timer(void)
{
    refresh_without_timer(false);
}

void test_refr_now_all_without_timers(void)
{
    refresh_without_timer(true);
}
#endif
