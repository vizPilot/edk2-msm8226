#ifndef __LIBRARY_QCOM_PLATFORM_USB_LIB_H__
#define __LIBRARY_QCOM_PLATFORM_USB_LIB_H__

#include <Platform/iomap.h>

/* Target helper functions exposed to USB driver */
typedef struct target_usb_iface target_usb_iface_t;
struct target_usb_iface {
  CONST CHAR16 *controller;

  VOID (*usb_init) (target_usb_iface_t *iface);
  VOID (*usb_stop) (target_usb_iface_t *iface);
  VOID (*mux_config) (target_usb_iface_t *iface);
  VOID (*phy_reset) (target_usb_iface_t *iface);
  VOID (*phy_init) (target_usb_iface_t *iface);
  VOID (*clock_init) (target_usb_iface_t *iface);
  VOID (*clock_bumpup_pipe3_clk) (target_usb_iface_t *iface);

  UINT32 (*get_qmp_rev) (target_usb_iface_t *iface);

  BOOLEAN vbus_override;
  BOOLEAN pll_override;
};

#define SESS_VLD_CTRL         (1 << 25)

#define USB_ID               (MSM_USB_BASE + 0x0000)
#define USB_HWGENERAL        (MSM_USB_BASE + 0x0004)
#define USB_HWHOST           (MSM_USB_BASE + 0x0008)
#define USB_HWDEVICE         (MSM_USB_BASE + 0x000C)
#define USB_HWTXBUF          (MSM_USB_BASE + 0x0010)
#define USB_HWRXBUF          (MSM_USB_BASE + 0x0014)
#define USB_SBUSCFG          (MSM_USB_BASE + 0x0090)
#define USB_AHB_MODE         (MSM_USB_BASE + 0x0098)

#define USBCMD_RESET   2
#define USBCMD_ATTACH  1

#define USBMODE_DEVICE 2
#define USBMODE_HOST   3

#define USB_GENCONFIG_2      (MSM_USB_BASE + 0x00A0)

/* ULPI registers */
#define ULPI_MISC_A_READ         0x96
#define ULPI_MISC_A_SET          0x97
#define ULPI_MISC_A_CLEAR        0x98

#define ULPI_MISC_A_VBUSVLDEXTSEL    (1 << 1)
#define ULPI_MISC_A_VBUSVLDEXT       (1 << 0)

#define USB_CAPLENGTH        (MSM_USB_BASE + 0x0100)	/* 8 bit */
#define USB_HCIVERSION       (MSM_USB_BASE + 0x0102)	/* 16 bit */
#define USB_HCSPARAMS        (MSM_USB_BASE + 0x0104)
#define USB_HCCPARAMS        (MSM_USB_BASE + 0x0108)
#define USB_DCIVERSION       (MSM_USB_BASE + 0x0120)	/* 16 bit */
#define USB_USBCMD           (MSM_USB_BASE + 0x0140)
#define USB_USBSTS           (MSM_USB_BASE + 0x0144)
#define USB_USBINTR          (MSM_USB_BASE + 0x0148)
#define USB_FRINDEX          (MSM_USB_BASE + 0x014C)
#define USB_DEVICEADDR       (MSM_USB_BASE + 0x0154)
#define USB_ENDPOINTLISTADDR (MSM_USB_BASE + 0x0158)
#define USB_BURSTSIZE        (MSM_USB_BASE + 0x0160)
#define USB_TXFILLTUNING     (MSM_USB_BASE + 0x0164)
#define USB_ULPI_VIEWPORT    (MSM_USB_BASE + 0x0170)
#define USB_ENDPTNAK         (MSM_USB_BASE + 0x0178)
#define USB_ENDPTNAKEN       (MSM_USB_BASE + 0x017C)
#define USB_PORTSC           (MSM_USB_BASE + 0x0184)
#define USB_OTGSC            (MSM_USB_BASE + 0x01A4)
#define USB_USBMODE          (MSM_USB_BASE + 0x01A8)
#define USB_ENDPTSETUPSTAT   (MSM_USB_BASE + 0x01AC)
#define USB_ENDPTPRIME       (MSM_USB_BASE + 0x01B0)
#define USB_ENDPTFLUSH       (MSM_USB_BASE + 0x01B4)
#define USB_ENDPTSTAT        (MSM_USB_BASE + 0x01B8)
#define USB_ENDPTCOMPLETE    (MSM_USB_BASE + 0x01BC)
#define USB_ENDPTCTRL(n)     (MSM_USB_BASE + 0x01C0 + (4 * (n)))
#define USB_OTG_HS_PHY_CTRL  (MSM_USB_BASE + 0x0240)
#define USB_OTG_HS_PHY_SEC_CTRL (MSM_USB_BASE + 0x0278)

#define GEN2_SESS_VLD_CTRL_EN (1 << 7)

/* ULPI bit map */
#define ULPI_WAKEUP           (1 << 31)
#define ULPI_RUN              (1 << 30)
#define ULPI_WRITE            (1 << 29)
#define ULPI_READ             (0 << 29)
#define ULPI_STATE_NORMAL     (1 << 27)
#define ULPI_ADDR(n)          (((n) & 255) << 16)
#define ULPI_DATA(n)          ((n) & 255)
#define ULPI_DATA_READ(n)     (((n) >> 8) & 255)

void ulpi_write(unsigned val, unsigned reg);

EFI_STATUS LibQcomPlatformUsbGetInterface(target_usb_iface_t *iface);

#endif
