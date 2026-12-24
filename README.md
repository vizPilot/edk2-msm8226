Attempt to create a minimal EDK2 for some MSM8226 Samsung devices

## Devices supported
Samsung Galaxy S5 Mini (kmini3g)

Samsung Galaxy Tab 4 10.1 3G (matisse3g)

Samsung Galaxy S3 Neo (s3ve3g) (not tested but should work)

## Status
Boots to Windows PE (tested with Windows RT 8.1 Setup), eMMC is working, the memory map is from WP target, ACPI from Lumia 830.

## Building
Tested on Ubuntu 24.04.

First, clone EDK2.

```
cd ..
git clone https://github.com/tianocore/edk2.git -b edk2-stable202408.01 --recursive
git clone https://github.com/tianocore/edk2-platforms.git
```

You should have all three directories side by side.

Next, install dependencies:

20.04 or later:

```
sudo apt install build-essential uuid-dev iasl git nasm python3-distutils crossbuild-essential-armel
```

Also see [EDK2 website](https://github.com/tianocore/tianocore.github.io/wiki/Using-EDK-II-with-Native-GCC#Install_required_software_from_apt)

Then ./firstrun.sh

Finally, ./script/s3neo.sh, or ./s5mini-debug.sh if you are planning to test on the S5 Mini Duos with stock BL.

Then make a image using AIK (Android Image Kitchen) and make a tar to flash with Odin.

# Credits

based on edk2-msm8226 by sonic011gamer [edk2-msm8226](https://github.com/sonic011gamer/edk2-msm8226).

SimpleFbDxe screen driver is from imbushuo's [Lumia950XLPkg](https://github.com/WOA-Project/Lumia950XLPkg).

SmemDxe driver is from Dominduchami's [Lumia830Pkg](https://github.com/Dominduchami/Lumia830Pkg).

UsbDxe and BoardDxe driver and libraries are from EFIDroid [uefi_edk2packages_EFIDroidPkg](https://github.com/efidroid/uefi_edk2packages_EFIDroidPkg).

SmdRpmDxe driver is also from Dominduchami's [Lumia830Pkg](https://github.com/Dominduchami/Lumia830Pkg).

KeypadDeviceImplLib driver is from cat12300000's [edk2-msm8226-hl3gds](https://github.com/cat12300000/edk2-msm8226-hl3gds).

SmBiosTableDxe driver is also from Dominduchami's [Lumia830Pkg](https://github.com/Dominduchami/Lumia830Pkg).

WinKernelFixupDxe driver is from notnoelchannel2's [edk2-goyawifi](https://github.com/samsung-goya/edk2-goyawifi).

Claude AI for helping me
