/**
 * @file lv_draw_dma2d.h
 *
 */

#ifndef LV_DRAW_DMA2D_H
#define LV_DRAW_DMA2D_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "../../lvgl_public.h"
#if LV_USE_DRAW_DMA2D

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    void (*init_cb)(void);
    void (*deinit_cb)(void);
    void (*prepare_cb)(void);
    lv_result_t (*wait_cb)(void);
} lv_draw_dma2d_platform_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Configure platform operations before lv_init(). The callbacks are copied.
 * NULL callbacks retain the default hardware setup and polling behavior.
 * prepare_cb runs before each transfer. For synchronous drawing, wait_cb must
 * return LV_RESULT_OK after completion or stop all DMA memory access before
 * returning LV_RESULT_INVALID. Failure disables DMA2D and aborts the current
 * rendering pass so the display can be redrawn by the remaining draw units.
 */
void lv_draw_dma2d_set_platform(const lv_draw_dma2d_platform_t * platform);

void lv_draw_dma2d_init(void);
void lv_draw_dma2d_deinit(void);

#if LV_USE_DRAW_DMA2D_INTERRUPT
void lv_draw_dma2d_transfer_complete_interrupt_handler(void);
#endif

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_DRAW_DMA2D*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_DRAW_DMA2D_H*/
