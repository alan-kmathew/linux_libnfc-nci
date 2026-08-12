/******************************************************************************
 *
 *  Copyright 2021 NXP
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 *
 ******************************************************************************/

#pragma once
#include <NfccTransport.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <poll.h>

/* NOTE: RST/VEN/IRQ are driven by the FTDI MPSSE adapter itself, not by the
 * host via sysfs GPIO. The sysfs pin plumbing that used to live here (PIN_INT
 * / PIN_ENABLE / PIN_FWDNLD, verifyPin(), gpio_set_*()) has been removed
 * rather than left stubbed, so nothing implies this build drives those lines.
 */
#define I2C_ADDRESS 0x28
#define I2C_BUS "/dev/i2c-1"
#define SPI_BUS "/dev/spidev7.0"
#define CRC_LEN 2
#define NORMAL_MODE_HEADER_LEN 3
#define FW_DNLD_HEADER_LEN 2
#define FW_DNLD_LEN_OFFSET 1
#define NORMAL_MODE_LEN_OFFSET 2
#define FRAGMENTSIZE_MAX PHNFC_I2C_FRAGMENT_SIZE
extern phTmlNfc_i2cfragmentation_t fragmentation_enabled;

class NfccAltTransport : public NfccTransport {
 public:
  NfccAltTransport();
  bool_t bFwDnldFlag = false;
  sem_t mTxRxSemaphore;

 public:
  void wait4interrupt(void);
  int SemTimedWait();
  void SemPost();
  int Flushdata(void* pDevHandle, uint8_t* pBuffer, int numRead);
  /*****************************************************************************
   **
   ** Function         Reset
   **
   ** Description      Reset NFCC device, using VEN pin
   **
   ** Parameters       pDevHandle     - valid device handle
   **                  level          - reset level
   **
   ** Returns           0   - reset operation success
   **                  -1   - reset operation failure
   **
   ****************************************************************************/
  int NfccReset(void* pDevHandle, NfccResetType eType);

  /*****************************************************************************
   **
   ** Function         EnableFwDnldMode
   **
   ** Description      updates the state to Download mode
   **
   ** Parameters       True/False
   **
   ** Returns          None
   ****************************************************************************/
  void EnableFwDnldMode(bool mode);

  /*****************************************************************************
   **
   ** Function         IsFwDnldModeEnabled
   **
   ** Description      Returns the current mode
   **
   ** Parameters       none
   **
   ** Returns           Current mode download/NCI
   ****************************************************************************/
  bool_t IsFwDnldModeEnabled(void);

  /*******************************************************************************
   **
   ** Function         GetIrqState
   **
   ** Description      Get state of IRQ GPIO.
   **
   **                  The host does not have visibility of the IRQ line on the
   **                  FTDI transport, so this always reports "read pending"
   **                  and the read path relies on the transport instead. Do
   **                  not treat the result as a real IRQ level.
   **
   ** Parameters       pDevHandle - valid device handle
   **
   ** Returns          Always 1.
   **
   *******************************************************************************/
  int GetIrqState(void* pDevHandle);
  int GetNfcState(void* pDevHandle);
  /*****************************************************************************
   **
   ** Function         ConfigurePin
   **
   ** Description      No-op. IRQ, VEN and Firmware Download are wired to the
   **                  FTDI MPSSE adapter and are not host-controlled.
   **
   ** Parameters       none
   **
   ** Returns           NFCSTATUS_SUCCESS always
   ****************************************************************************/
  int ConfigurePin();
};
