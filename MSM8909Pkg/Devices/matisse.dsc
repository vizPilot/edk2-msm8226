[Defines]
  PLATFORM_NAME                  = MSM8909Pkg
  PLATFORM_GUID                  = 28f1a3bf-193a-47e3-a7b9-5a435eaab2ee
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010019
  OUTPUT_DIRECTORY               = Build/$(PLATFORM_NAME)
  SUPPORTED_ARCHITECTURES        = ARM
  BUILD_TARGETS                  = DEBUG|RELEASE
  SKUID_IDENTIFIER               = DEFAULT
  FLASH_DEFINITION               = MSM8909Pkg/Devices/matisse.fdf

!include MSM8909Pkg/MSM8909Pkg.dsc

[PcdsFixedAtBuild.common]
  # System Memory (1.5GB)
  gArmTokenSpaceGuid.PcdSystemMemoryBase|0x00000000
  gArmTokenSpaceGuid.PcdSystemMemorySize|0x60000000
  
  # Touchscreen AVDD enable: i dont know (Atmel MXT1188S)
  gMSM8909PkgTokenSpaceGuid.PcdTouchAvddPmGpio|0

  # Framebuffer (1280x800)
  gMSM8909PkgTokenSpaceGuid.PcdMipiFrameBufferWidth|1280
  gMSM8909PkgTokenSpaceGuid.PcdMipiFrameBufferHeight|800
  gMSM8909PkgTokenSpaceGuid.PcdMipiFrameBufferVisibleWidth|1280
  gMSM8909PkgTokenSpaceGuid.PcdMipiFrameBufferVisibleHeight|800
