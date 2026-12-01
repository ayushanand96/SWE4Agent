/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */
///////////////////////////////////////////////////////////////////////////////
// THIS FILE IS IMMUTABLE. DO NOT EDIT IN ANY CASE.                          //
///////////////////////////////////////////////////////////////////////////////

// This file is a snapshot of an AIDL file. Do not edit it manually. There are
// two cases:
// 1). this is a frozen version file - do not edit this in any case.
// 2). this is a 'current' file. If you make a backwards compatible change to
//     the interface (from the latest frozen version), the build system will
//     prompt you to update this file with `m <name>-update-api`.
//
// You must not make a backward incompatible change to any AIDL file built
// with the aidl_interface module type with versions property set. The module
// type is used to build AIDL files in a way that they can be used across
// independently updatable components of the system. If a device is shipped
// with such a backward incompatible change, it has a high risk of breaking
// later when a module using the interface is updated, e.g., Mainline modules.

package vendor.panasonic.hardware.automotive.vehicle;
@Backing(type="int") @VintfStability
enum PowerComponent {
  DUMMY_0 = 0,
  AUDIO = 1,
  MEDIA = 2,
  DISPLAY = 3,
  BLUETOOTH = 4,
  WIFI = 5,
  CELLULAR = 6,
  ETHERNET = 7,
  PROJECTION = 8,
  NFC = 9,
  INPUT = 10,
  VOICE_INTERACTION = 11,
  VISUAL_INTERACTION = 12,
  TRUSTED_DEVICE_DETECTION = 13,
  LOCATION = 14,
  MICROPHONE = 15,
  CPU = 16,
  NUM = 17,
}
