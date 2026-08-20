#ifndef CALMNEST_BUILD_CONFIG_H
#define CALMNEST_BUILD_CONFIG_H

// Handover build feature switches.
// Features enabled here are aligned to the released V1.7 schematic.
// Display remains off because the project records conflict on the exact fitted
// controller/interface. NFC belongs to the PICO D4 on V1.7 and is not enabled
// on the S3.

#ifndef CALMNEST_ENABLE_STORAGE
#define CALMNEST_ENABLE_STORAGE 1
#endif

#ifndef CALMNEST_ENABLE_AUDIO
#define CALMNEST_ENABLE_AUDIO 1
#endif

#ifndef CALMNEST_ENABLE_WIFI
#define CALMNEST_ENABLE_WIFI 1
#endif

#ifndef CALMNEST_ENABLE_OTA
#define CALMNEST_ENABLE_OTA 1
#endif

#ifndef CALMNEST_ENABLE_INPUT
#define CALMNEST_ENABLE_INPUT 1
#endif

#ifndef CALMNEST_ENABLE_BOARD_COMM
#define CALMNEST_ENABLE_BOARD_COMM 1
#endif

#ifndef CALMNEST_ENABLE_POWER
#define CALMNEST_ENABLE_POWER 1
#endif

#ifndef CALMNEST_ENABLE_DISPLAY
#define CALMNEST_ENABLE_DISPLAY 0
#endif

#ifndef CALMNEST_ENABLE_NFC
#define CALMNEST_ENABLE_NFC 0
#endif

#endif
