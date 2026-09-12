#include "color.h"
#include "quantum.h"
#include "rgb_matrix.h"
#include "action_layer.h"

#include "indicators.h"
#include "defines.h"
#include "indicator_queue.h"
#include "socd_cleaner.h"

// clang-format off

/*  LED Matrix
ESC  F1    F2    F3    F4    F5    F6    F7    F8    F9    F10    F11    F12    DEL     ENCODER
21   20    19    18    17    16    15    14    13    12    11     10     9      8

`     1    2     3     4     5     6     7     8     9     0      -      =      BKSP    Home
22    23   24    25    26    27    28    29    30    31    32     33     34     35      7

Tab   Q    W     E     R     T     Y     U     I     O     P      [       ]      \      PGUP
49    48   47    46    45    44    43    42    41    40    39     38      37     36     6

CAPS  A    S     D     F     G     H     J     K     L     ;        '           ENTER   PGDN
50    51   52    53    54    55    56    57    58    59    60       61          62      5

SHIFT Z    X     C     V     B     N     M     ,     .     /        RSHIFT      UP
75    74   73    72    71    70    69    68    67    66    65       64          63

LCTRL    WIN    ALT            SPACE                 ALT   FN       LEFT        DOWN    RIGHT
76       77     78               79                  0     1        2           3       4
*/

// clang-format on


/************************************
 * RGB Indicators
 ************************************/

/*
 * Set an indicator color while respecting
 * the current RGB Matrix brightness.
 *
 * led_min and led_max are required because
 * RGB_MATRIX_INDICATOR_SET_COLOR() uses them
 * internally.
 */
static void set_indicator_color(
    uint8_t led,
    uint8_t r,
    uint8_t g,
    uint8_t b,
    uint8_t led_min,
    uint8_t led_max
) {
    uint8_t brightness = rgb_matrix_get_val();

    r = ((uint16_t)r * brightness) / 255;
    g = ((uint16_t)g * brightness) / 255;
    b = ((uint16_t)b * brightness) / 255;

    RGB_MATRIX_INDICATOR_SET_COLOR(led, r, g, b);
}


void blink_numbers(bool isEnabling) {
    /*
     * Number row LEDs:
     * 1 = 23
     * = = 34
     */
    for (int i = 34; i >= 23; i--) {
        if (isEnabling) {
            // Enabling = flash white
            indicator_enqueue(i, 200, 3, RGB_WHITE);
        } else {
            // Disabling = flash red
            indicator_enqueue(i, 150, 4, RGB_RED);
        }
    }
}


void blink_arrows(void) {
    indicator_enqueue(2, 200, 3, RGB_WHITE);  // LEFT
    indicator_enqueue(3, 200, 3, RGB_WHITE);  // DOWN
    indicator_enqueue(63, 200, 3, RGB_WHITE); // UP
    indicator_enqueue(4, 200, 3, RGB_WHITE);  // RIGHT
}


void blink_space(bool extended) {
    indicator_enqueue(79, 200, 3, RGB_WHITE); // SPACE

    if (extended) {
        indicator_enqueue(78, 200, 3, RGB_BLACK); // LEFT ALT
        indicator_enqueue(0, 200, 3, RGB_BLACK);  // RIGHT ALT
    }
}


void blink_NKRO(bool isEnabling) {
    if (isEnabling) {
        const uint8_t led_indexes[12] = {
            71, 70, 69, 68, 67, // V B N M ,
            55, 56, 57, 58,     // K J H G
            43, 42, 41          // Y U I
        };

        for (int i = 0; i < 12; i++) {
            indicator_enqueue(led_indexes[i], 200, 3, RGB_WHITE);
        }
    } else {
        const uint8_t led_indexes[4] = {
            70, 68, // B M
            56, 57  // H J
        };

        for (int i = 0; i < 4; i++) {
            indicator_enqueue(led_indexes[i], 150, 3, RGB_RED);
        }
    }
}


void highlight_fn_keys(uint8_t led_min, uint8_t led_max) {
    /*
     * Get current RGB color.
     * Force V to 255 so we can calculate the
     * complementary color at full brightness.
     *
     * set_indicator_color() then scales it back
     * down according to the user's brightness setting.
     */
    HSV current_hsv = rgb_matrix_get_hsv();
    current_hsv.v = 255;

    rgb_led_t rgb = hsv_to_rgb(current_hsv);
    rgb_led_t new_rgb = get_complementary_color(rgb, false);

    /*
     * F1 through = are LEDs 23 through 34.
     */
    for (int i = 34; i >= 23; i--) {
        set_indicator_color(
            i,
            new_rgb.r,
            new_rgb.g,
            new_rgb.b,
            led_min,
            led_max
        );
    }
}


bool rgb_matrix_indicators_advanced_user(
    uint8_t led_min,
    uint8_t led_max
) {
    uint8_t current_layer = get_highest_layer(layer_state);

    /*
     * Base layer
     */
    if (current_layer == 0) {
        if (rgb_matrix_get_flags() == LED_FLAG_INDICATOR) {
            for (int i = led_min; i < led_max; i++) {
                rgb_matrix_set_color(i, 0, 0, 0);
            }
        }
    }


    /*
     * Custom layers:
     *
     * Clear the RGB background so the
     * layer-specific indicators stand out.
     */
    if (IS_LAYER_ON(1) ||
        IS_LAYER_ON(2) ||
        IS_LAYER_ON(3) ||
        IS_LAYER_ON(4)) {

        for (int i = led_min; i <= led_max; i++) {
            RGB_MATRIX_INDICATOR_SET_COLOR(i, 0, 0, 0);
        }
    }


    /*
     * Layer 1 — Mouse / Fn layer
     *
     * Highlight:
     *
     *       W
     *     A S D
     *
     *     H J K L
     *
     * Shift       Space
     */
    if (IS_LAYER_ON(1)) {
        const uint8_t led_indexes[] = {
            47,             // W
            51, 52, 53,     // A S D
            56, 57, 58, 59, // H J K L
            75,             // Left Shift
            79              // Space
        };

        for (uint8_t i = 0; i < sizeof(led_indexes); i++) {
            set_indicator_color(
                led_indexes[i],
                0x00, 0x80, 0x80,
                led_min,
                led_max
            );
        }

        /*
         * SOCD status — Space
         *
         * ON  = dark green
         * OFF = dark red
         */
        if (socd_cleaner_enabled) {
            set_indicator_color(
                79,
                0x00, 0x35, 0x00,
                led_min,
                led_max
            );
        } else {
            set_indicator_color(
                79,
                0x35, 0x00, 0x00,
                led_min,
                led_max
            );
        }
    }


    /*
     * Layer 2 — Configuration
     */
    if (IS_LAYER_ON(2)) {

        // N = NKRO
        set_indicator_color(
            69,
            0xFF, 0x00, 0x00,
            led_min,
            led_max
        );

        // T = SnapTap
        set_indicator_color(
            44,
            0xFF, 0xA5, 0x00,
            led_min,
            led_max
        );

        // Q = Reset
        set_indicator_color(
            48,
            0xFF, 0xFF, 0x00,
            led_min,
            led_max
        );

        // Z = Clear EEPROM
        set_indicator_color(
            74,
            0x7A, 0x00, 0xFF,
            led_min,
            led_max
        );

        // S = SignalRGB
        set_indicator_color(
            52,
            0x00, 0xFF, 0x00,
            led_min,
            led_max
        );

        // O = OpenRGB
        set_indicator_color(
            40,
            0x00, 0xFF, 0xFF,
            led_min,
            led_max
        );
    }


    /*
     * Layer 3 — Numpad
     *
     * Highlight:
     *
     *     U I O
     *     J K L
     *     M , .
     */
    if (IS_LAYER_ON(3)) {
        const uint8_t led_indexes[] = {
            42, 41, 40, // U I O
            57, 58, 59, // J K L
            68, 67, 66  // M , .
        };

        for (uint8_t i = 0; i < sizeof(led_indexes); i++) {
            set_indicator_color(
                led_indexes[i],
                0x00, 0xFF, 0x00,
                led_min,
                led_max
            );
        }
    }


    /*
     * Layer 4 — Reset / EEPROM
     *
     * RESET        = ESC = LED 21
     * CLEAR EEPROM = .   = LED 66
     */
    if (IS_LAYER_ON(4)) {

        set_indicator_color(
            21,
            0xFF, 0x00, 0x00,
            led_min,
            led_max
        );

        set_indicator_color(
            66,
            0x7A, 0x00, 0xFF,
            led_min,
            led_max
        );
    }


    /*
     * Process queued indicators.
     */
    process_indicator_queue(led_min, led_max);

    return true;
}
