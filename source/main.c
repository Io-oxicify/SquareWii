#include <grrlib.h>

#include <stdlib.h>
#include <wiiuse/wpad.h>
#include <gccore.h>



int main(int argc, char **argv) {
    // Initialise the Graphics & Video subsystem
    GRRLIB_Init();

    // Initialise the Wiimotes
    WPAD_Init();
    PAD_Init();
    
    float x = 100;
    float y = 100;
    
    float vx = 2;
    float vy = 2;
    
    float width = 64;
    float height = 64;
    
    u32 color = (rand() & 0xFFFFFF00) | 0xFF;

    // Loop forever
    while(SYS_MainLoop()) {

        WPAD_ScanPads();  // Scan the Wiimotes
        PAD_ScanPads();

        // If [HOME] was pressed on the first Wiimote, break out of the loop
        if (WPAD_ButtonsDown(0) & WPAD_BUTTON_HOME)  break;
        if (PAD_ButtonsDown(0) & PAD_BUTTON_START)  break;
        if (WPAD_ButtonsDown(0) & WPAD_BUTTON_2) {GRRLIB_Exit(); SYS_ResetSystem(SYS_POWEROFF, 0, 0);}
        if (PAD_ButtonsDown(0) & PAD_TRIGGER_Z) {GRRLIB_Exit(); SYS_ResetSystem(SYS_POWEROFF, 0, 0);}

        x += vx;
        y += vy;
        
        if (x < 0)
        {
			x = 0;
			vx = -vx ;
			color = (rand() & 0xFFFFFF00) | 0xFF;
		}
		if (x > 640 - width)
		{
			x = 640 - width;
			vx = -vx;
			color = (rand() & 0xFFFFFF00) | 0xFF;
		}
		if (y < 0)
		{
			y = 0;
			vy = -vy;
			color = (rand() & 0xFFFFFF00) | 0xFF;
		}
		if (y > 480 - height)
		{
			y = 480 - height;
			vy = -vy;
			color = (rand() & 0xFFFFFF00) | 0xFF;
		}
		
		GRRLIB_Rectangle(
		    x,
		    y,
		    width,
		    height,
		    color,
		    true
		 ); 


        GRRLIB_Render();  // Render the frame buffer to the TV
    }

    GRRLIB_Exit(); // Be a good boy, clear the memory allocated by GRRLIB

    exit(0);  // Use exit() to exit a program, do not use 'return' from main()
}
