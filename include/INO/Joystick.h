#ifndef __INO_JOYSTICK_H__
#define __INO_JOYSTICK_H__

struct HINSTANCE__;
struct HWND__;

struct stDevice;

short INO_fn_wInit(struct HINSTANCE__ *hInstance, struct HWND__ *hWindow);

#define C_ulJoyDown             1 << 3
#define C_ulJoyLeft             1
#define C_ulJoyRight            1 << 1
#define C_ulJoyUp               1 << 2
#define C_ulJoyZDown            1 << 5
#define C_ulJoyZUp              1 << 4

#endif
