/**
 * @file lv_conf.h
 * Configuration file for v8.2.0
 */

/*
 * Copy this file as `lv_conf.h`
 * 1. simply next to the `lvgl` folder
 * 2. or any other places and
 *    - define `LV_CONF_INCLUDE_SIMPLE`
 *    - add the path as include path
 */

/* clang-format off */
#if 1 /*Set it to "1" to enable content*/

#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

/*====================
   COLOR SETTINGS
 *====================*/

/*Color depth: 1 (1 byte per pixel), 8 (RGB332), 16 (RGB565), 32 (ARGB8888)*/
#define LV_COLOR_DEPTH 16

/*Swap the 2 bytes of RGB565 color. Useful if the display has an 8-bit interface (e.g. SPI)*/
#define LV_COLOR_16_SWAP 0

/*Enable more complex drawing routines to manage screens transparency.
 *Can be used if the UI is above another layer, e.g. an OSD menu or video player.
 *Requires `LV_COLOR_DEPTH = 32` colors and the screen's `bg_opa` should be set to non LV_OPA_COVER value*/
#define LV_COLOR_SCREEN_TRANSP 0

/* Adjust color mix functions rounding. GPUs might calculate color mix (blending) differently.
 * 0: round down, 64: round up from x.75, 128: round up from half, 192: round up from x.25, 254: round up */
#define LV_COLOR_MIX_ROUND_OFS (LV_COLOR_DEPTH == 32 ? 0: 128)

/*Images pixels with this color will not be drawn if they are chroma keyed)*/
#define LV_COLOR_CHROMA_KEY lv_color_hex(0x00ff00)         /*pure green*/

/*=========================
   MEMORY SETTINGS
 *=========================*/

/*1: use custom malloc/free, 0: use the built-in `lv_mem_alloc()` and `lv_mem_free()`*/
#define LV_MEM_CUSTOM 0
#if LV_MEM_CUSTOM == 0
    /*Size of the memory available for `lv_mem_alloc()` in bytes (>= 2kB)*/
    #define LV_MEM_SIZE (48U * 1024U)          /*[bytes]*/

    /*Set an address for the memory pool instead of allocating it as a normal array. Can be in external SRAM too.*/
    #define LV_MEM_ADR 0     /*0: unused*/
    /*Instead of an address give a memory allocator that will be called to get a memory pool for LVGL. E.g. my_malloc*/
    #if LV_MEM_ADR == 0
        //#define LV_MEM_POOL_INCLUDE your_alloc_library  /* Uncomment if using an external allocator*/
        //#define LV_MEM_POOL_ALLOC   your_alloc          /* Uncomment if using an external allocator*/
    #endif

#else       /*LV_MEM_CUSTOM*/
    #define LV_MEM_CUSTOM_INCLUDE <stdlib.h>   /*Header for the dynamic memory function*/
    #define LV_MEM_CUSTOM_ALLOC   malloc
    #define LV_MEM_CUSTOM_FREE    free
    #define LV_MEM_CUSTOM_REALLOC realloc
#endif     /*LV_MEM_CUSTOM*/

/*Number of the intermediate memory buffer used during rendering and other internal processing mechanisms.
 *You will see an error log message if there wasn't enough buffers. */
#define LV_MEM_BUF_MAX_NUM 16

/*Use the standard `memcpy` and `memset` instead of LVGL's own functions. (Might or might not be faster).*/
#define LV_MEMCPY_MEMSET_STD 0

/*====================
   HAL SETTINGS
 *====================*/

/*Default display refresh period. LVG will redraw changed areas with this period time*/
#define LV_DISP_DEF_REFR_PERIOD 30      /*[ms]*/

/*Input device read period in milliseconds*/
#define LV_INDEV_DEF_READ_PERIOD 30     /*[ms]*/

/*Use a custom tick source that tells the elapsed time in milliseconds.
 *It removes the need to manually update the tick with `lv_tick_inc()`)*/
#define LV_TICK_CUSTOM 0
#if LV_TICK_CUSTOM
    #define LV_TICK_CUSTOM_INCLUDE "Arduino.h"         /*Header for the system time function*/
    #define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())    /*Expression evaluating to current system time in ms*/
#endif   /*LV_TICK_CUSTOM*/

/*Default Dot Per Inch. Used to initialize default sizes such as widgets sized, style paddings.
 *(Not so important, you can adjust it to modify default sizes and spaces)*/
#define LV_DPI_DEF 130     /*[px/inch]*/

/*=======================
 * FEATURE CONFIGURATION
 *=======================*/

/*-------------
 * Drawing
 *-----------*/

/*Enable complex draw engine.
 *Required to draw shadow, gradient, rounded corners, circles, arc, skew lines, image transformations or any masks*/
#define LV_DRAW_COMPLEX 1
#if LV_DRAW_COMPLEX != 0

    /*Allow buffering some shadow calculation.
     *LV_SHADOW_CACHE_SIZE is the max. shadow size to buffer, where shadow size is `shadow_width + radius`
     *Caching has LV_SHADOW_CACHE_SIZE^2 RAM cost*/
    #define LV_SHADOW_CACHE_SIZE 0

    /* Set number of maximally cached circle data.
     * The circumference of 1/4 circle are saved for anti-aliasing
     * radius * 4 bytes are used per circle (the most often used radiuses are saved)
     * 0: to disable caching */
    #define LV_CIRCLE_CACHE_SIZE 4

#endif /*LV_DRAW_COMPLEX*/

/*Default image cache size. Image caching keeps the images opened. 
 *If only the built-in image formats are used there is no real advantage of caching. (I.e. if no new image decoders are added)
 *With complex image decoders (e.g. PNG or JPG) caching can save the continuous open/decode of images.
 *However the opened images consume additional RAM.*/
#define LV_IMG_CACHE_DEF_SIZE 0

/*Maximum buffer size to allocate for rotation. Only used if software rotation is enabled in the display driver.*/
#define LV_DISP_ROT_MAX_BUF (10*1024)

/*-------------
 * GPU
 *-----------*/

/*Use STM32's DMA2D (aka Chrom Art) GPU*/
#define LV_USE_GPU_STM32_DMA2D 0
#if LV_USE_GPU_STM32_DMA2D
    /*Must be defined to include path of CMSIS header of target processor
    e.g. "stm32f769xx.h" or "stm32f429xx.h"*/
    #define LV_GPU_DMA2D_CMSIS_INCLUDE
#endif

/*Use SWM341's DMA2D GPU*/
#define LV_USE_GPU_SWM341_DMA2D 0

/*Use NXP's PXP GPU iMX RTxxx platforms*/
#define LV_USE_GPU_NXP_PXP 0
#if LV_USE_GPU_NXP_PXP
    /*1: Add default bare metal and FreeRTOS interrupt handlers for PXP
     *   The handlers will be available in: lvgl/src/draw/nxp/pxp_osa.c
     *0: PXP interrupts are not handled by LVGL*/
    #define LV_GPU_NXP_PXP_INTC_HANDLER 0

    /*1: Use CMSIS Device API for NVIC functions*/
    #define LV_GPU_NXP_PXP_INTC_CMSIS 0
#endif

/*Use NXP's VG-Lite GPU iMX RTxxx platforms*/
#define LV_USE_GPU_NXP_VG_LITE 0

/*Use SDL renderer API*/
#define LV_USE_GPU_SDL 0

/*-------------
 * Logging
 *-----------*/

/*Enable the log module*/
#define LV_USE_LOG 1

/*How important log should be added: 
 *LV_LOG_LEVEL_TRACE       A lot of logs to give detailed information
 *LV_LOG_LEVEL_INFO        Log important events
 *LV_LOG_LEVEL_WARN        Log if something unwanted happened but didn't cause a problem
 *LV_LOG_LEVEL_ERROR       Only critical issue, when the system may fail
 *LV_LOG_LEVEL_USER        Only logs added by the user
 *LV_LOG_LEVEL_NONE        Do not log anything*/
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN

/*1: Print the log with 'printf';
 *0: User need to register a callback with `lv_log_register_print_cb()`*/
#define LV_LOG_PRINTF 0

/*1: Enable print timestamp; Requires `LV_LOG_PRINTF` set to 1 OR `LV_USE_LOG` set to 1 
 *0: No timestamp*/
#define LV_LOG_USE_TIMESTAMP 0

/*1: Print file and line number of the log; Requires `LV_LOG_PRINTF` set to 1 OR `LV_USE_LOG` set to 1
 *0: No file and line number*/
#define LV_LOG_USE_FILE_LINE 0

/*-------------
 * Asserts
 *-----------*/

/*Enable asserts if an operation is failed or an invalid data is found.
 *If LV_USE_LOG is enabled an error message will be printed on failure*/
#define LV_USE_ASSERT_NULL          1   /*Check if the parameter is NULL. (Very fast, recommended)*/
#define LV_USE_ASSERT_MALLOC        1   /*Checks is the memory is successfully allocated or no. (Very fast, recommended)*/
#define LV_USE_ASSERT_STYLE         0   /*Check if the styles are properly initialized. (Fast)*/
#define LV_USE_ASSERT_MEM_INTEGRITY 0   /*Check the integrity of lv_mem after critical operations. (Slow)*/
#define LV_USE_ASSERT_OBJ           0   /*Check the object's type and existence (e.g. not deleted). (Slow)*/

/*-------------
 * Others
 *-----------*/

/*1: Show CPU usage and FPS count*/
#define LV_USE_PERF_MONITOR 0

/*1: Show the used memory and the memory fragmentation 
 * Requires LV_MEM_CUSTOM = 0*/
#define LV_USE_MEM_MONITOR 0

/*1: Draw random colored rectangles over the redrawn areas*/
#define LV_USE_REFR_DEBUG 0

/*1: Draw a red overlay for ARGB layers and a green overlay for RGB layers*/
#define LV_USE_LAYER_DEBUG 0

/*1: Assert if someone tries to create an object with `NULL` parent*/
#define LV_USE_USER_DATA 1

/*1: Use `lv_obj_send_event_cb` to send events to objects*/
#define LV_USE_EVENT_CB 1

/*1: Include the built-in examples*/
#define LV_USE_EXAMPLES 1

/*1: Include the built-in demos*/
#define LV_USE_DEMOS 1

/*=======================
 *  COMPILER SETTINGS
 *=======================*/

/*For big endian systems set to 1*/
#define LV_BIG_ENDIAN_SYSTEM 0

/*Define a custom attribute to `lv_tick_inc` function*/
#define LV_ATTRIBUTE_TICK_INC

/*Define a custom attribute to `lv_timer_handler` function*/
#define LV_ATTRIBUTE_TIMER_HANDLER

/*Define a custom attribute to `lv_disp_flush_ready` function*/
#define LV_ATTRIBUTE_FLUSH_READY

/*Required alignment size for buffers*/
#define LV_ATTRIBUTE_MEM_ALIGN_SIZE 1

/*Will be added where memories needs to be aligned (with -Os data might not be aligned to boundary by default).
 * E.g. __attribute__((aligned(4)))*/
#define LV_ATTRIBUTE_MEM_ALIGN

/*Attribute to mark large constant arrays for example font's bitmaps*/
#define LV_ATTRIBUTE_LARGE_CONST

/*Compiler prefix for a big array declaration in RAM*/
#define LV_ATTRIBUTE_LARGE_RAM_ARRAY

/*Place performance critical functions into a faster memory (e.g RAM)*/
#define LV_ATTRIBUTE_FAST_MEM

/*Export integer constant to binding. This macro is used with constants in the form of LV_<CONST>
 * in the lvgl/src/lv_misc/lv_types.h*/
#define LV_EXPORT_CONST_INT(int_value) struct _silence_gcc_warning /*The default value just prevents GCC warning*/

/*=======================
 *  FONT USAGE
 *=======================*/

/*Montserrat fonts with ASCII range and some symbols using bpp = 4
 *https://fonts.google.com/specimen/Montserrat*/
#define LV_FONT_MONTSERRAT_8  1
#define LV_FONT_MONTSERRAT_10 1
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_18 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_22 1
#define LV_FONT_MONTSERRAT_24 1
#define LV_FONT_MONTSERRAT_26 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_MONTSERRAT_30 1
#define LV_FONT_MONTSERRAT_32 1
#define LV_FONT_MONTSERRAT_34 1
#define LV_FONT_MONTSERRAT_36 1

/*Demonstrate special features*/
#define LV_FONT_MONTSERRAT_28_COMPRESSED 0  /*bpp = 3*/
#define LV_FONT_DEJAVU_16_PERSIAN_HEBREW 0  /*Hebrew, Arabic, Persian letters and all their forms*/
#define LV_FONT_SIMSUN_16_CJK            0  /*1000 most common CJK radicals*/

/*Pixel perfect monospace fonts*/
#define LV_FONT_UNSCII_8  1
#define LV_FONT_UNSCII_16 1

/*Optionally declare custom fonts here.*/
// #define LV_FONT_CUSTOM_DECLARE   LV_FONT_DECLARE(my_font_1) LV_FONT_DECLARE(my_font_2)

/*Enable handling large font and/or fonts with a lot of characters. 
 *The limit depends on the font size, font face and bpp.
 *Start with LV_FONT_FMT_TXT_LARGE = 0 and if you get an error enable it.*/
#define LV_FONT_FMT_TXT_LARGE 0

/*Enables/disables support for compressed fonts. */
#define LV_USE_FONT_COMPRESSED 0

/*=======================
 *  TEXT SETTINGS
 *=======================*/

/**
 * Select a character encoding for strings.
 * Your IDE or editor should have the same character encoding
 * - LV_TXT_ENC_UTF8
 * - LV_TXT_ENC_ASCII
 */
#define LV_TXT_ENC LV_TXT_ENC_UTF8

/*Can break (wrap) texts on these chars*/
#define LV_TXT_BREAK_CHARS " ,.;:-_)]}"

/*If a word is at least this long, will break wherever "preferred break points" are
 *Set to 0 to disable this*/
#define LV_TXT_LINE_BREAK_LONG_LEN 0

/*Minimum number of characters in a long word to put on a line before a break. 
 *Depends on LV_TXT_LINE_BREAK_LONG_LEN.*/
#define LV_TXT_LINE_BREAK_LONG_PRE_MIN_LEN 3

/*Minimum number of characters in a long word to put on a line after a break.
 *Depends on LV_TXT_LINE_BREAK_LONG_LEN.*/
#define LV_TXT_LINE_BREAK_LONG_POST_MIN_LEN 3

/*Support bidirectional texts. Allows mixing Left-to-Right and Right-to-Left texts.*/
#define LV_USE_BIDI 0
#if LV_USE_BIDI
    /*Set the default direction. Supported values: 'LTR', 'RTL' or 'AUTO'*/
    #define LV_BIDI_DEF_DIR LV_BIDI_DIR_AUTO
#endif

/*Enable Arabic/Persian processing
 *In these languages characters should be replaced with an other form based on their position in the text*/
#define LV_USE_ARABIC_PERSIAN_CHARS 0

/*=======================
 *  WIDGET USAGE
 *=======================*/

/*Documentation of the widgets: https://docs.lvgl.io/latest/en/html/widgets/index.html*/

#define LV_USE_ARC        1
#define LV_USE_BAR        1
#define LV_USE_BTN        1
#define LV_USE_BTNMATRIX  1
#define LV_USE_CALENDAR   1
#if LV_USE_CALENDAR
    #define LV_CALENDAR_WEEK_STARTS_MONDAY 0
    #define LV_CALENDAR_MAX_DATE_NUM 7
#endif

#define LV_USE_CANVAS     1
#define LV_USE_CHECKBOX   1
#define LV_USE_DROP_DOWN_LIST 1
#define LV_USE_IMG        1
#define LV_USE_IMGBTN     1
#define LV_USE_KEYBOARD   1
#define LV_USE_LABEL      1
#if LV_USE_LABEL
    #define LV_LABEL_TEXT_SELECTION 1 /*Enable selecting text of the label*/
    #define LV_LABEL_LONG_TXT_HINT 1  /*Store some extra info in labels to speed up drawing of very long texts*/
#endif

#define LV_USE_LINE       1
#define LV_USE_LIST       1
#define LV_USE_MENU       1
#define LV_USE_MSGBOX     1
#define LV_USE_ROLLER     1
#if LV_USE_ROLLER
    #define LV_ROLLER_INF_PAGES 7 /*Number of extra "pages" when the roller is infinite*/
#endif

#define LV_USE_SLIDER     1
#define LV_USE_SPINBOX    1
#define LV_USE_SPINNER    1
#define LV_USE_SWITCH     1
#define LV_USE_TABVIEW    1
#define LV_USE_TABLE      1
#define LV_USE_TEXTAREA   1
#if LV_USE_TEXTAREA
    #define LV_TEXTAREA_DEF_PWD_SHOW_TIME 1500    /*ms*/
#endif

#define LV_USE_TILEVIEW   1
#define LV_USE_WIN        1

/*=======================
 *  THEMES
 *=======================*/

/*=======================
 *  LVGL THEME
 *=======================*/

/*Enable a theme to use
 *LV_THEME_DEFAULT     A simple, impressive and very complete theme
 *LV_THEME_MODERN      Flat theme with bold colors and light shadows
 *LV_THEME_MONO        Monochrome theme for monochrome displays
 *LV_THEME_MATERIAL    Material theme for a modern look
 *LV_THEME_ALIEN       Dark futuristic theme
 *LV_THEME_NIGHT       Dark theme with large paddings and gaps
 *LV_THEME_TEMPLATE    Template theme for easier theme creation*/
/*#define LV_USE_THEME_DEFAULT     1*/
/*#define LV_USE_THEME_MODERN      1*/
/*#define LV_USE_THEME_MONO        1*/
/*#define LV_USE_THEME_MATERIAL    1*/
/*#define LV_USE_THEME_ALIEN       1*/
/*#define LV_USE_THEME_NIGHT       1*/
/*#define LV_USE_THEME_TEMPLATE    1*/

#if LV_USE_THEME_DEFAULT
    #define LV_THEME_DEFAULT_COLOR_PRIMARY lv_color_hex(0x009688)
    #define LV_THEME_DEFAULT_COLOR_SECONDARY lv_color_hex(0x2196F3)
    #define LV_THEME_DEFAULT_FLAG LV_THEME_DEFAULT_FLAG_LIGHT 
    #define LV_THEME_DEFAULT_FONT_SMALL &lv_font_montserrat_10
    #define LV_THEME_DEFAULT_FONT_NORMAL &lv_font_montserrat_14
    #define LV_THEME_DEFAULT_FONT_SUBTITLE &lv_font_montserrat_16
    #define LV_THEME_DEFAULT_FONT_TITLE &lv_font_montserrat_18
#endif

#if LV_USE_THEME_MODERN
    #define LV_THEME_MODERN_COLOR_PRIMARY lv_color_hex(0x009688)
    #define LV_THEME_MODERN_COLOR_SECONDARY lv_color_hex(0x2196F3)
    #define LV_THEME_MODERN_FLAG LV_THEME_MODERN_FLAG_LIGHT
    #define LV_THEME_MODERN_FONT_SMALL &lv_font_montserrat_10
    #define LV_THEME_MODERN_FONT_NORMAL &lv_font_montserrat_14
    #define LV_THEME_MODERN_FONT_SUBTITLE &lv_font_montserrat_16
    #define LV_THEME_MODERN_FONT_TITLE &lv_font_montserrat_18
#endif

#if LV_USE_THEME_MONO
    #define LV_THEME_MONO_COLOR_PRIMARY lv_color_hex(0x000000)
    #define LV_THEME_MONO_FLAG LV_THEME_MONO_FLAG_LIGHT
    #define LV_THEME_MONO_FONT_SMALL &lv_font_montserrat_10
    #define LV_THEME_MONO_FONT_NORMAL &lv_font_montserrat_14
    #define LV_THEME_MONO_FONT_SUBTITLE &lv_font_montserrat_16
    #define LV_THEME_MONO_FONT_TITLE &lv_font_montserrat_18
#endif

#if LV_USE_THEME_MATERIAL
    #define LV_THEME_MATERIAL_COLOR_PRIMARY lv_color_hex(0x009688)
    #define LV_THEME_MATERIAL_FLAG LV_THEME_MATERIAL_FLAG_LIGHT
    #define LV_THEME_MATERIAL_FONT_SMALL &lv_font_montserrat_10
    #define LV_THEME_MATERIAL_FONT_NORMAL &lv_font_montserrat_14
    #define LV_THEME_MATERIAL_FONT_SUBTITLE &lv_font_montserrat_16
    #define LV_THEME_MATERIAL_FONT_TITLE &lv_font_montserrat_18
#endif

#if LV_USE_THEME_ALIEN
    #define LV_THEME_ALIEN_COLOR_PRIMARY lv_color_hex(0x505050)
    #define LV_THEME_ALIEN_FLAG LV_THEME_ALIEN_FLAG_LIGHT
#endif

#if LV_USE_THEME_NIGHT
    #define LV_THEME_NIGHT_COLOR_PRIMARY lv_color_hex(0x3a4ea6)
    #define LV_THEME_NIGHT_FLAG LV_THEME_NIGHT_FLAG_LIGHT
#endif

#if LV_USE_THEME_TEMPLATE
    #define LV_THEME_TEMPLATE_COLOR_PRIMARY lv_color_hex(0x009688)
    #define LV_THEME_TEMPLATE_FLAG LV_THEME_TEMPLATE_FLAG_LIGHT
    #define LV_THEME_TEMPLATE_FONT_SMALL &lv_font_montserrat_10
    #define LV_THEME_TEMPLATE_FONT_NORMAL &lv_font_montserrat_14
    #define LV_THEME_TEMPLATE_FONT_SUBTITLE &lv_font_montserrat_16
    #define LV_THEME_TEMPLATE_FONT_TITLE &lv_font_montserrat_18
#endif

/*=======================
 *  LAYOUTS
 *=======================*/

/*Documentation of the layouts: https://docs.lvgl.io/latest/en/html/layouts/index.html*/

/*#define LV_USE_LAYOUT_FLEX 1*/
/*#define LV_USE_LAYOUT_GRID 1*/

/*=======================
 *  MISCELLANEOUS
 *=======================*/

/*1: Enable API to take snapshot for object*/
#define LV_USE_SNAPSHOT 0

/*1: Enable SVG parser*/
#define LV_USE_SVG 0

/*1: Enable PNG decoder*/
#define LV_USE_PNG 0

/*1: Enable JPG decoder*/
#define LV_USE_JPG 0

/*1: Enable TTF decoder*/
#define LV_USE_TTF 0

/*1: Enable FreeType library*/
#define LV_USE_FREETYPE 0

/*1: Enable FILESYSTEM (required by some other modules)*/
#define LV_USE_FS 0
#if LV_USE_FS
    /*Path to open files*/
    #define LV_FS_PATH ""
#endif

/*====================
 * EXAMPLES
 *====================*/

/*Enable the examples to be built with the library*/
#define LV_USE_EXAMPLES 1

/*====================
 * DEMOS
 *====================*/

/*Enable the demo to be built with the library*/
#define LV_USE_DEMOS 1

#if LV_USE_DEMOS

    /*Show some widget*/
    #define LV_USE_DEMO_WIDGETS 0
    #if LV_USE_DEMO_WIDGETS
        #define LV_DEMO_WIDGETS_SLIDESHOW 0
    #endif

    /*Demonstrate the usage of encoder and keyboard*/
    #define LV_USE_DEMO_KEYPAD_AND_ENCODER 0

    /*Benchmark your system*/
    #define LV_USE_DEMO_BENCHMARK 0

    /*Stress test for LVGL*/
    #define LV_USE_DEMO_STRESS 0

    /*Music player demo*/
    #define LV_USE_DEMO_MUSIC 0
    #if LV_USE_DEMO_MUSIC
        #define LV_DEMO_MUSIC_SQUARE   0
        #define LV_DEMO_MUSIC_LANDSCAPE 0
        #define LV_DEMO_MUSIC_ROUND   0
        #define LV_DEMO_MUSIC_LARGE   0
        #define LV_DEMO_MUSIC_AUTO_PLAY 0
    #endif

    /*Demonstrate scroll settings*/
    #define LV_USE_DEMO_SCROLL 0

#endif /*LV_USE_DEMOS*/

/*====================
 * OTHERS
 *====================*/

/*1: Enable lvgl to be used as a library*/
#define LV_LIBRARY 0

/*0: LVGL is in a project which uses one C file per module
 *1: LVGL is in a project which uses a single C file with all the modules*/
#define LV_ONE_FILE 0

#endif /*LV_CONF_H*/

#endif /*End of "Content enable"*/
