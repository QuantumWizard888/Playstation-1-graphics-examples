#include <sys/types.h>	// This provides typedefs needed by libgte.h and libgpu.h
#include <stdio.h>	    // Not necessary but include it anyway
#include <libetc.h>	    // Includes some functions that controls the display
#include <libgte.h>	    // GTE header, not really used but libgpu.h depends on it
#include <libgpu.h>	    // GPU library header

#define OTLEN 8         // Ordering table length (recommended to set as a define
                        // so it can be changed easily)

DISPENV disp[2];
DRAWENV draw[2];
int db = 0;

u_long ot[2][OTLEN];    // Ordering table length
char pribuff[2][32768]; // Primitive buffer
char *nextpri;          // Next primitive pointer

void display() {
    
    DrawSync(0);                // Wait for any graphics processing to finish
    
    VSync(0);                   // Wait for vertical retrace

    PutDispEnv(&disp[db]);      // Apply the DISPENV/DRAWENVs
    PutDrawEnv(&draw[db]);

    SetDispMask(1);             // Enable the display

    DrawOTag(ot[db]+OTLEN-1);   // Draw the ordering table
    
    db = !db;                   // Swap buffers on every pass (alternates between 1 and 0)
    nextpri = pribuff[db];      // Reset next primitive pointer
    
}

int main() {
    
    TILE *tile;                     // Primitive pointer to first tile
    TILE *tile_other;               // Primitive pointer to second tile
    
    // Reset graphics
    ResetGraph(0);

    // First buffer
    SetDefDispEnv(&disp[0], 0, 0, 320, 240);
    SetDefDrawEnv(&draw[0], 0, 240, 320, 240);
    // Second buffer
    SetDefDispEnv(&disp[1], 0, 240, 320, 240);
    SetDefDrawEnv(&draw[1], 0, 0, 320, 240);

    draw[0].isbg = 1;               // Enable clear
    setRGB0(&draw[0], 63, 0, 127);  // Set clear color (dark purple)
    draw[1].isbg = 1;
    setRGB0(&draw[1], 63, 0, 127);

    nextpri = pribuff[0];           // Set initial primitive pointer address
    
    FntLoad(960, 0);
    // Create the text stream
    FntOpen(0, 10, 320, 224, 0, 200);

    // Start x and y coordinates for sprites
    int pos_x = 16;             // First sprite position x
    int pos_y = 16;             // First sprite position y
    int pos_other_x = 128;      // Second sprite position x
    int pos_other_y = 32;       // Second sprite position y
    // Primitive sprites x and y size
    int size_x = 64;            // First sprite size x
    int size_y = 64;            // First sprite size y
    int size_other_x = 32;      // Second sprite size x
    int size_other_y = 32;      // Second sprite size y
    // x and y velocity
    int vel_x = 2;              // First sprite velocity x
    int vel_y = 1;              // First sprite velocity y
    int vel_other_x = -1;        // Second sprite velocity x
    int vel_other_y = 1;        // Second sprite velocity y

    while(1) {

        ClearOTagR(ot[db], OTLEN);  // Clear ordering table
        
        FntPrint("PS1 RENDER IS WORKING!\n");
        FntPrint("X pos (left, right): %d, %d\n", pos_x, pos_x+size_x);
        FntPrint("Y pos (top, down): %d, %d\n", pos_y, pos_y+size_y);
        FntPrint("X other pos (left, right): %d, %d\n", pos_other_x, pos_other_x+size_other_x);
        FntPrint("Y other pos (top, down): %d, %d", pos_other_y, pos_other_y+size_other_y);
        FntFlush(-1);

        // FIRST SPRITE
        tile = (TILE*)nextpri;          // Cast next primitive
        
        setTile(tile);                  // Initialize the primitive (very important)
        setXY0(tile, pos_x, pos_y);     // Set start primitive (x,y) position
        setWH(tile, size_x, size_y);    // Set primitive size
        setRGB0(tile, 255, 0, 0);       // Set color yellow
        addPrim(ot[db], tile);          // Add primitive to the ordering table
        
        //nextpri += sizeof(TILE);    // Advance the next primitive pointer (original code by Lameguy64) - can be turned off
        
        // SECOND SPRITE
        tile++;                         // Re-cast tile to the new nextpri address

        setTile(tile_other);                                // Initialize the second primitive
        setXY0(tile_other, pos_other_x, pos_other_y);       // Set start (x,y) position
        setWH(tile_other, size_other_x, size_other_y);      // Set primitive size
        setRGB0(tile_other, 0, 255, 43);                    // Set color cyan
        addPrim(ot[db], tile_other);                        // Add primitive to the ordering table
        
        nextpri = (char*)tile_other;    // Advance the next primitive pointer again
        
        // Moving sprites and screen borders collision
        // --- X axis ---
        // First sprite
        pos_x += vel_x;
        if ((pos_x + size_x > 320) || (pos_x < 0))
        {
            vel_x *= -1;
        }

        // Second sprite
        pos_other_x += vel_other_x;
        if ((pos_other_x + size_other_x > 320) || (pos_other_x < 0))
        {
            vel_other_x *= -1;
        }

        // --- Y axis ---
        // First sprite
        pos_y += vel_y;
        if ((pos_y + size_y > 240) || (pos_y < 0))
        {
            vel_y *= -1;
        }

        //Second  sprite
        pos_other_y += vel_other_y;
        if ((pos_other_y + size_other_y > 240) || (pos_other_y < 0))
        {
            vel_other_y *= -1;
        }

        // --- Sprites Collision and bouncing ---
        // Logic for collision detection: Checks if vertical and horizontal sides of two sprites are overlapping (one in another). Universal expression for checking every case of overlapping (you can prove geometrically)
        // X axis
        if (pos_x < pos_other_x + size_other_x && pos_x + size_x > pos_other_x &&
            pos_y < pos_other_y + size_other_y && pos_y + size_y > pos_other_y)
        {
            // Overlapping protection (reversing) for the both sprites along x axis
            pos_x -= vel_x;                 
            pos_other_x -= vel_other_x;     
            // Mirror bouncing for x axis
            vel_x ^= vel_other_x;
            vel_other_x ^= vel_x;
            vel_x ^= vel_other_x;
        }
        // Y axis
        if (pos_x < pos_other_x + size_other_x && pos_x + size_x > pos_other_x &&
            pos_y < pos_other_y + size_other_y && pos_y + size_y > pos_other_y)
        {
            // Overlapping protection (reversing) for the both sprites along y axis
            pos_y -= vel_y;                 
            pos_other_y -= vel_other_y;     
            // Mirror bouncing for y axis
            vel_y ^= vel_other_y;
            vel_other_y ^= vel_y;
            vel_y ^= vel_other_y;
        }
        // Update the display
        display();
        
    }
    
    return 0;
}
