
#ifndef _BOARD_CONFIG_H_
#define _BOARD_CONFIG_H_

#include <driver/gpio.h>
#include <esp_codec_dev_defaults.h>

// ---------------------------------------------------------------------------
// Cardputer ADV (M5Stack) audio configuration.
//
// The ADV revision (schematic Sch_M5CardputerAdv_v1.0, 2025-06-20) uses an
// ES8311 codec (U6) driven over I2C, plus an NS4150B speaker amplifier (U5)
// whose CTRL/enable line is held high in hardware (R23 pull-up + Q4/HP_DET),
// so no PA enable GPIO is required from firmware.
//
// This replaces the original Cardputer's codec-less PDM-mic + raw-I2S-amp
// design. Pin map taken directly from the ADV schematic (ES8311 net labels):
//   CCLK->G9 (SCL), CDATA->G8 (SDA), SCLK->G41 (BCLK), LRCK->G43 (WS),
//   DSDIN->G42 (DOUT, to speaker), ASDOUT->G46 (DIN, from mic).
// ---------------------------------------------------------------------------
#define AUDIO_INPUT_SAMPLE_RATE  16000
#define AUDIO_OUTPUT_SAMPLE_RATE 16000

// ES8311 control bus (I2C)
#define AUDIO_CODEC_I2C_SDA_PIN  GPIO_NUM_8   // ES8311 CDATA
#define AUDIO_CODEC_I2C_SCL_PIN  GPIO_NUM_9   // ES8311 CCLK
#define AUDIO_CODEC_ES8311_ADDR  ES8311_CODEC_DEFAULT_ADDR

// ES8311 audio data bus (I2S standard mode)
#define AUDIO_I2S_GPIO_MCLK GPIO_NUM_NC       // MCLK unused; clock derived from BCLK
#define AUDIO_I2S_GPIO_BCLK GPIO_NUM_41       // ES8311 SCLK
#define AUDIO_I2S_GPIO_WS   GPIO_NUM_43       // ES8311 LRCK
#define AUDIO_I2S_GPIO_DOUT GPIO_NUM_42       // ES8311 DSDIN  (ESP -> codec -> speaker)
#define AUDIO_I2S_GPIO_DIN  GPIO_NUM_46       // ES8311 ASDOUT (mic -> codec -> ESP)

// NS4150B amplifier enable is hardware-controlled (no GPIO needed)
#define AUDIO_CODEC_GPIO_PA  GPIO_NUM_NC

#define BOOT_BUTTON_GPIO        GPIO_NUM_0
#define VOLUME_UP_BUTTON_GPIO   GPIO_NUM_NC
#define VOLUME_DOWN_BUTTON_GPIO GPIO_NUM_NC

#define DISPLAY_SPI_MOSI_PIN GPIO_NUM_35
#define DISPLAY_SPI_SCK_PIN GPIO_NUM_36
#define DISPLAY_DC_PIN GPIO_NUM_34
#define DISPLAY_SPI_CS_PIN GPIO_NUM_37
#define DISPLAY_RES GPIO_NUM_33
#define DISPLAY_WIDTH   240
#define DISPLAY_HEIGHT  135
#define DISPLAY_SWAP_XY  true
#define DISPLAY_MIRROR_X true
#define DISPLAY_MIRROR_Y false
#define BACKLIGHT_INVERT false
#define DISPLAY_OFFSET_X  40
#define DISPLAY_OFFSET_Y  55
#define DISPLAY_BACKLIGHT_PIN GPIO_NUM_38
#define DISPLAY_BACKLIGHT_OUTPUT_INVERT false

#endif // _BOARD_CONFIG_H_
