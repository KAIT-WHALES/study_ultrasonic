#include "kernel_cfg.h"
#include "app.h"

#include <stdio.h>
#include <spike/hub/display.h>
#include <spike/hub/speaker.h>
#include <spike/hub/system.h>
#include <serial/serial.h>
#include <serial/newlib.h>
#include <syssvc/serial.h>
#include <spike/pup/ultrasonicsensor.h>

#define beep() hub_speaker_play_tone(NOTE_C4, 100)
static const pbio_port_id_t
  sonic_sensor_port    = PBIO_PORT_ID_F;

/* メインタスク(起動時にのみ関数コールされる) */
void main_task(intptr_t unused) {

  // Connect to BT
  pbio_error_t err = serial_opn_por(SIO_BLUETOOTH_PORTID);
  pup_device_t *sonic = pup_ultrasonic_sensor_get_device(sonic_sensor_port);
  if (err != E_OK) {
    beep();
    hub_display_text_scroll("PAIRING FAILED", 100);
    dly_tsk(5*1000*1000);
    hub_system_shutdown();
  }
  FILE *fp = serial_open_newlib_file(SIO_BLUETOOTH_PORTID);
  if (fp == NULL) {
    beep();
    hub_display_text_scroll("INVALID PORTID", 100);
    dly_tsk(5*1000*1000);
    hub_system_shutdown();
  }
  while (1) {
    
    int dist=pup_ultrasonic_sensor_distance(sonic);
    fprintf(fp, "%d\n ", dist);

  }

  hub_system_shutdown();

  /* タスク終了 */
  ext_tsk();
}
