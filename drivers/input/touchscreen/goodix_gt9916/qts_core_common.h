/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _QTS_CORE_COMMON_H_
#define _QTS_CORE_COMMON_H_

#include <linux/i2c.h>
#include <linux/spi/spi.h>
#include <linux/interrupt.h>
#include <linux/errno.h>

enum qts_client_type {
	QTS_CLIENT_PRIMARY_TOUCH,
	QTS_CLIENT_SECONDARY_TOUCH,
};

enum qts_bus_type {
	QTS_BUS_TYPE_NONE,
	QTS_BUS_TYPE_I2C,
	QTS_BUS_TYPE_SPI,
};

struct qts_vendor_ops {
	int (*suspend)(void *data);
	int (*resume)(void *data);
	int (*enable_touch_irq)(void *data, bool en);
	int (*get_irq_num)(void *data);
	int (*pre_la_tui_enable)(void *data);
	int (*post_la_tui_enable)(void *data);
	int (*pre_la_tui_disable)(void *data);
	int (*post_la_tui_disable)(void *data);
	int (*pre_le_tui_enable)(void *data);
	int (*post_le_tui_enable)(void *data);
	int (*pre_le_tui_disable)(void *data);
	int (*post_le_tui_disable)(void *data);
	irqreturn_t (*irq_handler)(int irq, void *data);
};

struct qts_vendor_data {
	enum qts_client_type client_type;
	enum qts_bus_type bus_type;
	struct i2c_client *client;
	struct spi_device *spi;
	void *vendor_data;
	bool schedule_suspend;
	bool schedule_resume;
	struct qts_vendor_ops qts_vendor_ops;
};

static inline int qts_client_register(struct qts_vendor_data data)
{
	return -ENODEV;
}

static inline void qts_client_unregister(struct qts_vendor_data data)
{
}

#endif
