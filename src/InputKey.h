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
#else
    #error "INPUT_DEVICE не задан. Укажи INPUT_JOYSTICK или INPUT_ENCODER в config.h"
#endif
