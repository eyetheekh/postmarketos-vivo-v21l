// SPDX-License-Identifier: GPL-2.0-only
// Vivo Y21L (PD1309F_EX) Novatek NT35510S 480x854 command-mode DSI panel,
// Tianma variant ("qcom,mdss_dsi_nt35510s_fwvga_cmd_tm" in the stock DTB).
//
// The init sequence is replayed from the stock Android DTB
// (PD1309F_EX_A_1.17.2): `qcom,mdss-dsi-on-command` of the _tm node,
// converted by script; not run through the generic panel generator.
//
// UNVERIFIED on hardware: reset polarity (levels replayed literally,
// reset-gpios must be GPIO_ACTIVE_HIGH), generic-write vs DCS packet types.

#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/gpio/consumer.h>
#include <linux/mod_devicetable.h>
#include <linux/module.h>
#include <linux/regulator/consumer.h>

#include <video/mipi_display.h>

#include <drm/drm_mipi_dsi.h>
#include <drm/drm_modes.h>
#include <drm/drm_panel.h>
#include <drm/drm_probe_helper.h>

static bool cmd_mode;
module_param(cmd_mode, bool, 0444);
MODULE_PARM_DESC(cmd_mode, "Use DSI command mode instead of video mode");

struct y21l_tm {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct regulator_bulk_data supplies[2];
	struct gpio_desc *reset_gpio;
};

static inline struct y21l_tm *to_y21l_tm(struct drm_panel *panel)
{
	return container_of(panel, struct y21l_tm, panel);
}

static void y21l_tm_reset(struct y21l_tm *ctx)
{
	/* stock: qcom,mdss-dsi-reset-sequence = <1 10 0 10 1 40> */
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	msleep(10);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(10);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	msleep(40);
}

static int y21l_tm_on(struct y21l_tm *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0xaa, 0x55, 0xa5, 0x80);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6f, 0x02);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xf2, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x6f, 0x07);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xf7, 0x28);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0xaa, 0x55, 0xa5, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xf0, 0x55, 0xaa, 0x52, 0x08, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb6, 0x34, 0x44, 0x44);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb0, 0x0f, 0x0f, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb7, 0x24, 0x34, 0x34);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb1, 0x0f, 0x0f, 0x0f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb8, 0x24, 0x24, 0x24);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbf, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb2, 0x00, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb3, 0x08, 0x08, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb5, 0x08, 0x08, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb9, 0x34, 0x34, 0x34);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xba, 0x14, 0x14, 0x14);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbc, 0x00, 0x78, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbd, 0x00, 0x78, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd1, 0x00, 0x00, 0x00, 0x9b, 0x00, 0xc3, 0x00, 0xe1, 0x00, 0xf8, 0x01, 0x1c, 0x01, 0x3a, 0x01, 0x68, 0x01, 0x8c, 0x01, 0xc4, 0x01, 0xf0, 0x02, 0x37, 0x02, 0x71, 0x02, 0x73, 0x02, 0xa4, 0x02, 0xd9, 0x02, 0xfa, 0x03, 0x2a, 0x03, 0x48, 0x03, 0x71, 0x03, 0x8b, 0x03, 0xb3, 0x03, 0xcb, 0x03, 0xde, 0x03, 0xf7, 0x03, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd2, 0x01, 0x4e, 0x01, 0x54, 0x01, 0x5e, 0x01, 0x69, 0x01, 0x73, 0x01, 0x84, 0x01, 0x94, 0x01, 0xb0, 0x01, 0xc5, 0x01, 0xee, 0x02, 0x12, 0x02, 0x4e, 0x02, 0x80, 0x02, 0x82, 0x02, 0xaf, 0x02, 0xe3, 0x03, 0x02, 0x03, 0x33, 0x03, 0x50, 0x03, 0x7a, 0x03, 0x95, 0x03, 0xb8, 0x03, 0xcc, 0x03, 0xe3, 0x03, 0xfe, 0x03, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd3, 0x00, 0xf1, 0x00, 0xfa, 0x01, 0x0a, 0x01, 0x1a, 0x01, 0x28, 0x01, 0x40, 0x01, 0x57, 0x01, 0x7d, 0x01, 0x98, 0x01, 0xca, 0x01, 0xf5, 0x02, 0x39, 0x02, 0x71, 0x02, 0x73, 0x02, 0xa5, 0x02, 0xd9, 0x02, 0xf9, 0x03, 0x2a, 0x03, 0x49, 0x03, 0x79, 0x03, 0xa1, 0x03, 0xd8, 0x03, 0xe0, 0x03, 0xe2, 0x03, 0xfb, 0x03, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd4, 0x00, 0x00, 0x00, 0x9b, 0x00, 0xc3, 0x00, 0xe1, 0x00, 0xf8, 0x01, 0x1c, 0x01, 0x3a, 0x01, 0x68, 0x01, 0x8c, 0x01, 0xc4, 0x01, 0xf0, 0x02, 0x37, 0x02, 0x71, 0x02, 0x73, 0x02, 0xa4, 0x02, 0xd9, 0x02, 0xfa, 0x03, 0x2a, 0x03, 0x48, 0x03, 0x71, 0x03, 0x8b, 0x03, 0xb3, 0x03, 0xcb, 0x03, 0xde, 0x03, 0xf7, 0x03, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd5, 0x01, 0x4e, 0x01, 0x54, 0x01, 0x5e, 0x01, 0x69, 0x01, 0x73, 0x01, 0x84, 0x01, 0x94, 0x01, 0xb0, 0x01, 0xc5, 0x01, 0xee, 0x02, 0x12, 0x02, 0x4e, 0x02, 0x80, 0x02, 0x82, 0x02, 0xaf, 0x02, 0xe3, 0x03, 0x02, 0x03, 0x33, 0x03, 0x50, 0x03, 0x7a, 0x03, 0x95, 0x03, 0xb8, 0x03, 0xcc, 0x03, 0xe3, 0x03, 0xfe, 0x03, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xd6, 0x00, 0xf1, 0x00, 0xfa, 0x01, 0x0a, 0x01, 0x1a, 0x01, 0x28, 0x01, 0x40, 0x01, 0x57, 0x01, 0x7d, 0x01, 0x98, 0x01, 0xca, 0x01, 0xf5, 0x02, 0x39, 0x02, 0x71, 0x02, 0x73, 0x02, 0xa5, 0x02, 0xd9, 0x02, 0xf9, 0x03, 0x2a, 0x03, 0x49, 0x03, 0x79, 0x03, 0xa1, 0x03, 0xd8, 0x03, 0xe0, 0x03, 0xe2, 0x03, 0xfb, 0x03, 0xff);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xf0, 0x55, 0xaa, 0x52, 0x08, 0x00);
	/*
	 * DOPCTR: stock 0xec = RAMKP|DSITE|DSIG|EOTP|N565, i.e. DSI command mode.
	 * In video mode also set DSIM (BIT(4)), or the panel ignores the video
	 * stream and keeps showing its uninitialised GRAM (noise).
	 */
	if (cmd_mode)
		mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb1, 0xec, 0x00);
	else
		mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb1, 0xfc, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb5, 0x6b);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb6, 0x05);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb7, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb8, 0x01, 0x07, 0x07, 0x07);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbc, 0x00, 0x00, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc1, 0x19);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc9, 0x40, 0x82, 0x00, 0xaa, 0xaa, 0x81, 0xc7, 0x4b, 0xd8, 0x05);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x35, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2a, 0x00, 0x00, 0x01, 0xdf);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x2b, 0x00, 0x00, 0x03, 0x55);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbd, 0x01, 0x84, 0x0c, 0x1b);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0x35, 0x00);
	mipi_dsi_dcs_exit_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);
	mipi_dsi_dcs_set_display_on_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 20);

	return dsi_ctx.accum_err;
}

static int y21l_tm_off(struct y21l_tm *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	/* stock off-command: 28 (wait 50), 10 (wait 120) */
	mipi_dsi_dcs_set_display_off_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 50);
	mipi_dsi_dcs_enter_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 120);

	return dsi_ctx.accum_err;
}

static int y21l_tm_prepare(struct drm_panel *panel)
{
	struct y21l_tm *ctx = to_y21l_tm(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	dev_info(dev, "prepare\n");
	ret = regulator_bulk_enable(ARRAY_SIZE(ctx->supplies), ctx->supplies);
	if (ret < 0) {
		dev_err(dev, "Failed to enable regulators: %d\n", ret);
		return ret;
	}

	y21l_tm_reset(ctx);

	ret = y21l_tm_on(ctx);
	if (ret < 0) {
		dev_err(dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 0);
		regulator_bulk_disable(ARRAY_SIZE(ctx->supplies), ctx->supplies);
		return ret;
	}

	/* ponytail: bring-up diagnostics, drop once the panel shows a picture */
	{
		u8 pm = 0, id[3] = { 0 };
		int r0 = mipi_dsi_dcs_get_power_mode(ctx->dsi, &pm);
		int r1 = mipi_dsi_dcs_read(ctx->dsi, 0xda, &id[0], 1);
		int r2 = mipi_dsi_dcs_read(ctx->dsi, 0xdb, &id[1], 1);
		int r3 = mipi_dsi_dcs_read(ctx->dsi, 0xdc, &id[2], 1);

		dev_info(dev, "on() ok, cmd_mode=%d; power_mode ret=%d val=0x%02x; id ret=%d/%d/%d val=%02x %02x %02x\n",
			 cmd_mode, r0, pm, r1, r2, r3, id[0], id[1], id[2]);
	}

	return 0;
}

static int y21l_tm_unprepare(struct drm_panel *panel)
{
	struct y21l_tm *ctx = to_y21l_tm(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	ret = y21l_tm_off(ctx);
	if (ret < 0)
		dev_err(dev, "Failed to un-initialize panel: %d\n", ret);

	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	regulator_bulk_disable(ARRAY_SIZE(ctx->supplies), ctx->supplies);

	return 0;
}

static const struct drm_display_mode y21l_tm_mode = {
	/* stock porches: hfp 76 hsw 70 hbp 76, vfp 6 vsw 5 vbp 27, 60 Hz */
	.clock = (480 + 76 + 70 + 76) * (854 + 6 + 5 + 27) * 60 / 1000,
	.hdisplay = 480,
	.hsync_start = 480 + 76,
	.hsync_end = 480 + 76 + 70,
	.htotal = 480 + 76 + 70 + 76,
	.vdisplay = 854,
	.vsync_start = 854 + 6,
	.vsync_end = 854 + 6 + 5,
	.vtotal = 854 + 6 + 5 + 27,
	.width_mm = 55,
	.height_mm = 98,
	.type = DRM_MODE_TYPE_DRIVER,
};

static int y21l_tm_get_modes(struct drm_panel *panel,
			     struct drm_connector *connector)
{
	return drm_connector_helper_get_modes_fixed(connector, &y21l_tm_mode);
}

static const struct drm_panel_funcs y21l_tm_funcs = {
	.prepare = y21l_tm_prepare,
	.unprepare = y21l_tm_unprepare,
	.get_modes = y21l_tm_get_modes,
};

/*
 * ponytail: bring-up debug interface, delete once the panel shows a picture.
 *   echo "b1 fc 00" > raw        generic write of the given bytes
 *   echo "0a 1"     > dcsread    DCS read <reg> <len>, result in dmesg
 *   echo 1          > pattern    fill GRAM with R/G/B bands via DCS 2c/3c
 */
static int y21l_tm_parse_hex(const char *buf, u8 *out, int max)
{
	int n = 0;
	unsigned int v;
	int used;

	while (n < max && sscanf(buf, " %x%n", &v, &used) == 1) {
		out[n++] = v;
		buf += used;
	}
	return n;
}

static ssize_t raw_store(struct device *dev, struct device_attribute *attr,
			 const char *buf, size_t count)
{
	struct mipi_dsi_device *dsi = to_mipi_dsi_device(dev);
	u8 data[64];
	int n = y21l_tm_parse_hex(buf, data, sizeof(data));
	ssize_t ret;

	if (n < 1)
		return -EINVAL;
	ret = mipi_dsi_generic_write(dsi, data, n);
	dev_info(dev, "raw write %*ph -> %zd\n", n, data, ret);
	return ret < 0 ? ret : count;
}
static DEVICE_ATTR_WO(raw);

static ssize_t dcsread_store(struct device *dev, struct device_attribute *attr,
			     const char *buf, size_t count)
{
	struct mipi_dsi_device *dsi = to_mipi_dsi_device(dev);
	u8 arg[2], data[32] = { 0 };
	ssize_t ret;

	if (y21l_tm_parse_hex(buf, arg, 2) != 2 || !arg[1] || arg[1] > sizeof(data))
		return -EINVAL;
	ret = mipi_dsi_dcs_read(dsi, arg[0], data, arg[1]);
	dev_info(dev, "dcs read %02x len %d -> %zd: %*ph\n", arg[0], arg[1], ret,
		 (int)arg[1], data);
	return ret < 0 ? ret : count;
}
static DEVICE_ATTR_WO(dcsread);

static ssize_t pattern_store(struct device *dev, struct device_attribute *attr,
			     const char *buf, size_t count)
{
	struct mipi_dsi_device *dsi = to_mipi_dsi_device(dev);
	const size_t chunk = 1000, total = 480 * 854;
	size_t px = 0, i;
	ssize_t ret = 0;
	u8 *p;

	p = kmalloc(1 + chunk * 3, GFP_KERNEL);
	if (!p)
		return -ENOMEM;

	mipi_dsi_dcs_set_column_address(dsi, 0, 479);
	mipi_dsi_dcs_set_page_address(dsi, 0, 853);
	while (px < total) {
		size_t n = min(chunk, total - px);

		p[0] = px ? MIPI_DCS_WRITE_MEMORY_CONTINUE : MIPI_DCS_WRITE_MEMORY_START;
		for (i = 0; i < n; i++) {
			size_t row = (px + i) / 480;
			u8 *q = &p[1 + i * 3];

			q[0] = row < 285 ? 0xff : 0;
			q[1] = (row >= 285 && row < 570) ? 0xff : 0;
			q[2] = row >= 570 ? 0xff : 0;
		}
		ret = mipi_dsi_dcs_write_buffer(dsi, p, 1 + n * 3);
		if (ret < 0)
			break;
		px += n;
	}
	kfree(p);
	dev_info(dev, "pattern: wrote %zu of %zu px, last ret %zd\n", px, total, ret);
	return ret < 0 ? ret : count;
}
static DEVICE_ATTR_WO(pattern);

static ssize_t dcsw_store(struct device *dev, struct device_attribute *attr,
			  const char *buf, size_t count)
{
	struct mipi_dsi_device *dsi = to_mipi_dsi_device(dev);
	u8 data[64];
	int n = y21l_tm_parse_hex(buf, data, sizeof(data));
	ssize_t ret;

	if (n < 1)
		return -EINVAL;
	ret = mipi_dsi_dcs_write_buffer(dsi, data, n);
	dev_info(dev, "dcs write %*ph (%s) -> %zd\n", n, data,
		 dsi->mode_flags & MIPI_DSI_MODE_LPM ? "LP" : "HS", ret);
	return ret < 0 ? ret : count;
}
static DEVICE_ATTR_WO(dcsw);

static ssize_t hs_store(struct device *dev, struct device_attribute *attr,
			const char *buf, size_t count)
{
	struct mipi_dsi_device *dsi = to_mipi_dsi_device(dev);
	bool hs;

	if (kstrtobool(buf, &hs))
		return -EINVAL;
	if (hs)
		dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;
	else
		dsi->mode_flags |= MIPI_DSI_MODE_LPM;
	dev_info(dev, "commands now sent in %s\n", hs ? "HS" : "LP");
	return count;
}
static DEVICE_ATTR_WO(hs);

static struct attribute *y21l_tm_attrs[] = {
	&dev_attr_dcsw.attr,
	&dev_attr_hs.attr,
	&dev_attr_raw.attr,
	&dev_attr_dcsread.attr,
	&dev_attr_pattern.attr,
	NULL
};
ATTRIBUTE_GROUPS(y21l_tm);

static int y21l_tm_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct y21l_tm *ctx;
	int ret;

	ctx = devm_kzalloc(dev, sizeof(*ctx), GFP_KERNEL);
	if (!ctx)
		return -ENOMEM;

	/* stock DSI node: vdd = 8916_l17, vddio = 8916_l6 */
	ctx->supplies[0].supply = "vdd";
	ctx->supplies[1].supply = "vddio";
	ret = devm_regulator_bulk_get(dev, ARRAY_SIZE(ctx->supplies), ctx->supplies);
	if (ret < 0)
		return dev_err_probe(dev, ret, "Failed to get regulators\n");

	ctx->reset_gpio = devm_gpiod_get(dev, "reset", GPIOD_OUT_LOW);
	if (IS_ERR(ctx->reset_gpio))
		return dev_err_probe(dev, PTR_ERR(ctx->reset_gpio),
				     "Failed to get reset-gpios\n");

	ctx->dsi = dsi;
	mipi_dsi_set_drvdata(dsi, ctx);

	dsi->lanes = 2;
	dsi->format = MIPI_DSI_FMT_RGB888;
	/* stock: on/off-command-state = "dsi_lp_mode" */
	dsi->mode_flags = MIPI_DSI_MODE_LPM | MIPI_DSI_CLOCK_NON_CONTINUOUS;
	/*
	 * msm8916-mainline drives the generated "command mode" Vivo panels with
	 * video-mode DSI flags (see panel-vivo-nt35510s.c); try that by default.
	 */
	if (!cmd_mode)
		dsi->mode_flags |= MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_VIDEO_BURST |
				   MIPI_DSI_MODE_VIDEO_HSE | MIPI_DSI_MODE_NO_EOT_PACKET;

	drm_panel_init(&ctx->panel, dev, &y21l_tm_funcs, DRM_MODE_CONNECTOR_DSI);
	ctx->panel.prepare_prev_first = true;

	ret = drm_panel_of_backlight(&ctx->panel);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to get backlight\n");

	drm_panel_add(&ctx->panel);

	ret = mipi_dsi_attach(dsi);
	if (ret < 0) {
		drm_panel_remove(&ctx->panel);
		return dev_err_probe(dev, ret, "Failed to attach to DSI host\n");
	}

	return 0;
}

static void y21l_tm_remove(struct mipi_dsi_device *dsi)
{
	struct y21l_tm *ctx = mipi_dsi_get_drvdata(dsi);
	int ret;

	ret = mipi_dsi_detach(dsi);
	if (ret < 0)
		dev_err(&dsi->dev, "Failed to detach from DSI host: %d\n", ret);

	drm_panel_remove(&ctx->panel);
}

static const struct of_device_id y21l_tm_of_match[] = {
	{ .compatible = "vivo,y21l-nt35510s-tm" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, y21l_tm_of_match);

static struct mipi_dsi_driver y21l_tm_driver = {
	.probe = y21l_tm_probe,
	.remove = y21l_tm_remove,
	.driver = {
		.name = "panel-vivo-y21l-nt35510s-tm",
		.of_match_table = y21l_tm_of_match,
		.dev_groups = y21l_tm_groups,
	},
};
module_mipi_dsi_driver(y21l_tm_driver);

MODULE_DESCRIPTION("DRM driver for the Tianma NT35510S 480x854 command mode panel (Vivo Y21L)");
MODULE_LICENSE("GPL");
