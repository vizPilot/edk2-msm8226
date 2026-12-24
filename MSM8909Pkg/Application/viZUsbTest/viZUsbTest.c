#include <Uefi.h>

#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include <Protocol/EFIDroidUsbDevice.h>

EFI_STATUS
EFIAPI
UefiMain (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS Status;
  USB_DEVICE_PROTOCOL *UsbDevice;

  Print(L"\n");
  Print(L"=============================\n");
  Print(L"       viZUsbTest v0.1\n");
  Print(L"=============================\n\n");

  Print(L"Searching USB Device Protocol...\n\n");

  UsbDevice = NULL;

  Status = gBS->LocateProtocol(
                  &gEFIDroidUsbDeviceProtocolGuid,
                  NULL,
                  (VOID **)&UsbDevice
                  );

  if (EFI_ERROR(Status)) {
    Print(L"[FAIL] USB Device Protocol not found.\n");
    Print(L"Status: %r\n", Status);
    return Status;
  }

  Print(L"[ OK ] USB Device Protocol found!\n\n");

  Print(L"Checking protocol functions...\n");

  Print(L"Start:                  %s\n",
        UsbDevice->Start != NULL ? L"OK" : L"MISSING");

  Print(L"Stop:                   %s\n",
        UsbDevice->Stop != NULL ? L"OK" : L"MISSING");

  Print(L"Transfer:               %s\n",
        UsbDevice->Transfer != NULL ? L"OK" : L"MISSING");

  Print(L"AllocateTransferBuffer: %s\n",
        UsbDevice->AllocateTransferBuffer != NULL ? L"OK" : L"MISSING");

  Print(L"FreeTransferBuffer:     %s\n",
        UsbDevice->FreeTransferBuffer != NULL ? L"OK" : L"MISSING");

  Print(L"\nUSB protocol inspection completed.\n");

  Print(L"\nPress any key to exit...\n");

  gBS->WaitForEvent(
         1,
         &gST->ConIn->WaitForKey,
         NULL
         );
  return EFI_SUCCESS;
}
