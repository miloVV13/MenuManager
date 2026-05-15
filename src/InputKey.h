#pragma once
#include "config.h"

#if INPUT_DEVICE == INPUT_JOYSTICK
    #include "JeyKey.h"
    #define InitInput  InitJeyKey
    #define ReadInput  ReadJeyKey
#elif INPUT_DEVICE == INPUT_ENCODER
    #include "EncKey.h"
    #define InitInput  InitEncKey
    #define ReadInput  ReadEncKey
#elif INPUT_DEVICE == INPUT_SERIAL
    #include "SerialKey.h"
    #define InitInput  InitSerialKey
    #define ReadInput  ReadSerialKey
#else
    #error "INPUT_DEVICE не задан. Укажи INPUT_JOYSTICK, INPUT_ENCODER или INPUT_SERIAL в config.h"
#endif
