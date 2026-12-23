/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Reconstructed Teksun hardware abstraction header (teksunhw.h)
 * Verified against UMIDIGI A9 Pro (64GB) stock teksunhw partition (TLV tags 0x01..0x23)
 * and tekhw_lcm_mt6771/tekhw_common_lcm.c.
 */
#ifndef __TEKSUNHW_H__
#define __TEKSUNHW_H__

#ifdef BUILD_LK
#include <stdint.h>
#include <debug.h>
typedef uint8_t  tekhw_u8;
typedef uint16_t tekhw_u16;
typedef uint32_t tekhw_u32;
#define TEKHW_TRACE(fmt, args...) \
	dprintf(INFO, "tekhwlog-lk: func:%s line:%d : " fmt, __func__, __LINE__, ##args)
#define TEKHW_ASSERT(cond) do { if (!(cond)) { TEKHW_TRACE("ASSERT failed: %s\n", #cond); } } while (0)
#else
#include <linux/types.h>
#include <linux/printk.h>
#include <linux/bug.h>
typedef u8  tekhw_u8;
typedef u16 tekhw_u16;
typedef u32 tekhw_u32;
#define TEKHW_TRACE(fmt, args...) \
	pr_info("tekhwlog-k: func:%s line:%d : " fmt, __func__, __LINE__, ##args)
#define TEKHW_ASSERT(cond) WARN_ON(!(cond))
#endif

/*
 * Verified TEKHW LCM command bytecodes (from stock teksunhw partition & tekhw_common_lcm.c)
 */
enum tekhw_lcm_cmd_opcode {
	TEKHW_DSI_SET_CMDQ            = 0x9100,
	TEKHW_DSI_SET_CMDQ_V2         = 0x9200,
	TEKHW_DSI_WRITE_CMD           = 0x9300,
	TEKHW_DSI_WRITE_REGS          = 0x9400,
	TEKHW_LCD_DELAY_MS            = 0xA000,
	TEKHW_DSI_DCS_READ_LCM_REG_V2 = 0xB100,
	TEKHW_LCD_RESET_CMD           = 0xD000,
};

/*
 * Binary TLV field descriptor used by tekhw_lcd_data
 */
typedef struct {
	tekhw_u16 size;
	const char *buffer;
} tekhw_item;

/*
 * LCD panel descriptor (tags 0x01 .. 0x23 in teksunhw binary partition)
 */
typedef struct {
	tekhw_item type;                   /* 0x01 */
	tekhw_item width;                  /* 0x02 */
	tekhw_item height;                 /* 0x03 */
	tekhw_item te_mode;                /* 0x04 */
	tekhw_item te_edge_polarity;       /* 0x05 */
	tekhw_item mode;                   /* 0x06 */
	tekhw_item lane_num;               /* 0x07 */
	tekhw_item color_order;            /* 0x08 */
	tekhw_item trans_seq;              /* 0x09 */
	tekhw_item padding;                /* 0x0a */
	tekhw_item format;                 /* 0x0b */
	tekhw_item packet_size;            /* 0x0c */
	tekhw_item ps;                     /* 0x0d */
	tekhw_item vertical_sync_active;   /* 0x0e */
	tekhw_item vertical_backporch;     /* 0x0f */
	tekhw_item vertical_frontporch;    /* 0x10 */
	tekhw_item horizontal_sync_active; /* 0x11 */
	tekhw_item horizontal_backporch;   /* 0x12 */
	tekhw_item horizontal_frontporch;  /* 0x13 */
	tekhw_item pll_clock;              /* 0x14 */
	tekhw_item ssc_disable;            /* 0x15 */
	tekhw_item name;                   /* 0x16 */
	tekhw_item read_id_mask;           /* 0x17 */
	tekhw_item read_id;                /* 0x18 */
	tekhw_item lcd_id;                 /* 0x19 */
	tekhw_item init;                   /* 0x1a */
	tekhw_item enter_sleep;            /* 0x1b */
	tekhw_item exist_sleep;            /* 0x1c */
	tekhw_item need_esd_check;         /* 0x1d */
	tekhw_item noncont_clock;          /* 0x1e */
	tekhw_item noncont_clock_period;   /* 0x1f */
	tekhw_item gpio_id_pin;            /* 0x20 */
	tekhw_item gpio_power;             /* 0x21 */
	tekhw_item physical_width;         /* 0x22 */
	tekhw_item physical_height;        /* 0x23 */
} tekhw_lcd_data;

extern tekhw_lcd_data *tekhw_current_lcd_data_ptr;

#ifndef BUILD_LK
int tekhw_lcm_i2c_write_bytes(unsigned char addr, unsigned char value);
#endif

#endif /* __TEKSUNHW_H__ */
