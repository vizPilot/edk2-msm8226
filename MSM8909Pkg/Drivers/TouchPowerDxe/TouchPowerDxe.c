/** @file
  Touchscreen power-up for the Galaxy S5 Mini (SM-G800H, kmini3g).

  The touch controller is a Cypress TrueTouch Gen5 (cyttsp5) at I2C address 0x24 on a
  bit-banged bus (Linux "i2c-gpio"): SDA = TLMM GPIO 18, SCL = TLMM GPIO 19, IRQ = TLMM GPIO 17.
  Its analog supply (AVDD, "Touch En") is PM8226 GPIO 6, and its I/O rail is 8226_lvs1.

  Taken from the stock device tree (kmini3g):
    tsp,avdd-gpio = <&pm8226_gpios 6 0x01>
    gpio@c500 { qcom,pin-num = <6>; qcom,mode = <1 (output)>; qcom,output-type = <0 (CMOS)>;
                qcom,pull = <5 (no pull)>; qcom,vin-sel = <3>; qcom,out-strength = <3 (high)>; }

  This driver drives PM8226 GPIO 6 high and leaves GPIO 17/18/19 as plain GPIO inputs (no pull),
  so Windows can take over the pins. It does NOT touch 8226_lvs1: that rail is owned by the RPM
  and is normally already on (it also feeds the display and the sensors). If the controller does
  not answer on the bus, that rail and the polarity of GPIO 6 are the first things to check.

  The driver does nothing unless PcdTouchAvddPmGpio is non-zero, so other devices that share
  this platform are unaffected.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Library/TimerLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/QcomGpioTlmm.h>
#include <Protocol/QcomPm8x41.h>

#define TOUCH_IRQ_GPIO   17
#define TOUCH_SDA_GPIO   18
#define TOUCH_SCL_GPIO   19
#define TLMM_FUNC_GPIO   0
#define PM_GPIO_PULL_NO  5     // DIG_PULL_CTL value 5 = no pull (the header names it RESV_2)

EFI_STATUS
EFIAPI
TouchPowerDxeEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  QCOM_PM8X41_PROTOCOL      *Pm;
  QCOM_GPIO_TLMM_PROTOCOL   *Tlmm;
  struct pm8x41_gpio        Cfg;
  UINT32                    AvddGpio;
  UINTN                     Pins[3] = { TOUCH_IRQ_GPIO, TOUCH_SDA_GPIO, TOUCH_SCL_GPIO };
  UINTN                     I;
  EFI_STATUS                Status;

  AvddGpio = FixedPcdGet32 (PcdTouchAvddPmGpio);
  if (AvddGpio == 0) {
    return EFI_SUCCESS;
  }

  Status = gBS->LocateProtocol (&gQcomPm8x41ProtocolGuid, NULL, (VOID **)&Pm);
  if (EFI_ERROR (Status)) {
    return Status;
  }
  Status = gBS->LocateProtocol (&gQcomGpioTlmmProtocolGuid, NULL, (VOID **)&Tlmm);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  // AVDD: PM8226 GPIO, CMOS push-pull output, driven high (function field = output level)
  ZeroMem (&Cfg, sizeof (Cfg));
  Cfg.direction     = PM_GPIO_DIR_OUT;
  Cfg.output_buffer = PM_GPIO_OUT_CMOS;
  Cfg.pull          = PM_GPIO_PULL_NO;
  Cfg.vin_sel       = 3;
  Cfg.out_strength  = PM_GPIO_OUT_DRIVE_HIGH;
  Cfg.function      = PM_GPIO_FUNC_HIGH;
  Pm->pm8x41_gpio_config ((UINT8)AvddGpio, &Cfg);

  // let the supply settle before anything talks to the controller
  MicroSecondDelay (20 * 1000);

  // bus and interrupt pins: plain GPIO, input, no internal pull
  for (I = 0; I < ARRAY_SIZE (Pins); I++) {
    Tlmm->SetFunction (Pins[I], TLMM_FUNC_GPIO);
    Tlmm->SetPull (Pins[I], GPIO_PULL_NONE);
    Tlmm->DirectionInput (Pins[I]);
  }

  DEBUG ((DEBUG_INFO, "TouchPower: PM GPIO %d high, TLMM %d/%d/%d as GPIO\n",
          AvddGpio, TOUCH_IRQ_GPIO, TOUCH_SDA_GPIO, TOUCH_SCL_GPIO));
  return EFI_SUCCESS;
}
