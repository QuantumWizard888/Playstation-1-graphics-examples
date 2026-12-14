#include <sys/types.h>	// This provides typedefs needed by libgte.h and libgpu.h
#include <stdio.h>	    // Not necessary but include it anyway
#include <libetc.h>	    // Includes some functions that controls the display
#include <libgte.h>	    // GTE header, not really used but libgpu.h depends on it
#include <libgpu.h>	    // GPU library header

#define OTLEN 1         // Ordering table length (recommended to set as a define
                        // so it can be changed easily)
#define WIDTH 320       
#define HEIGHT 240      
#define STAR_SIZE 1     
#define NUMBER_OF_STARS 100
#define PKT_SIZE (NUMBER_OF_STARS*sizeof(TILE)) // Size of PS1 graphics packet that is used by GTE (size of TILE multiplied by number of stars)
#define CENTER_X (WIDTH/2)
#define CENTER_Y (HEIGHT/2)
#define Z_MAX 2048  //Maximum depth of the screen, which us used as a start point for stars spawning
#define STAR_SPEED 12

long stars_x[NUMBER_OF_STARS], stars_y[NUMBER_OF_STARS];
short stars_z[NUMBER_OF_STARS];

DISPENV disp[2];
DRAWENV draw[2];
int db = 0;

u_long ot[2][OTLEN];    // Ordering table length
u_long pkt[2][PKT_SIZE/4];  // GTE graphics packet array

unsigned long prng_seed = 0x12345678;   // Seend value used in pseudo random generator

// XORSHIFT pseudo random generation algorithm by George Marsaglia
unsigned long xorshift_prng(void) {
    unsigned long x = prng_seed;

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;

    prng_seed = x;
    return x;
}

// Stars initialization function
void init_stars(void) {
    int i = 0;
    for (i; i < NUMBER_OF_STARS; i++) {
        stars_x[i] = (long)xorshift_prng()>>14; // Values for width
        stars_y[i] = (long)xorshift_prng()>>14; // Values for height
        stars_z[i] = 1+(xorshift_prng()&(Z_MAX -1));    // Values for depth, i.e. Z axis
    }
}

// Stars drawing function
void draw_stars() {
    int i = 0;
    TILE *tile = (TILE *)pkt[db];   // Primitive pointer to TILE

    for (i; i < NUMBER_OF_STARS; i++) {
        stars_z[i] -= STAR_SPEED;   // Flying through stars effect by decreasing the Z depth
        if (stars_z[i] <= 0) {  // When stars are very close to the end of Z depth create new "layer" of stars
            stars_x[i] = (long)xorshift_prng()>>14;
            stars_y[i] = (long)xorshift_prng()>>14;
            stars_z[i] = Z_MAX;
        }

        int pos_x = (stars_x[i]/stars_z[i]) + (CENTER_X);   // Flying through stars 3D effect, X axis component
        int pos_y = (stars_y[i]/stars_z[i]) + (CENTER_Y);   // Flying through stars 3D effect, Y axis component

        if ((pos_x >=0 && pos_x < WIDTH) && (pos_y >=0 && pos_y < HEIGHT)) {    // When coming closer to the viewer -> change brightness
            u_char star_colour = 255 - ((stars_z[i] - 1) >> 3); // -1 so stars won't blink when initial draw and u_char so it fits perferctly to 0...255

            setTile(tile);  // Initialize the primitive (very important)
            setXY0(tile, pos_x, pos_y); // Set start primitive (x,y) position
            setWH(tile, STAR_SIZE, STAR_SIZE);  // Set primitive size
            setRGB0(tile, star_colour, star_colour, star_colour);   // Set primitive colour
            addPrim(ot[db], tile);  // Add primitive to the ordering table

            tile++; // Re-cast tile to the new address
        }
    }
}

void display() {

    DrawSync(0);                // Wait for any graphics processing to finish
    
    VSync(0);                   // Wait for vertical retrace

    PutDispEnv(&disp[db]);      // Apply the DISPENV/DRAWENVs
    PutDrawEnv(&draw[db]);

    SetDispMask(1);             // Enable the display

    DrawOTag(ot[db]+OTLEN-1);   // Draw the ordering table
    
    db = !db;                   // Swap buffers on every pass (alternates between 1 and 0)
    
}

int main() {
    
    // Reset graphics
    ResetGraph(0);

    // First buffer
    SetDefDispEnv(&disp[0], 0, 0, WIDTH, HEIGHT);
    SetDefDrawEnv(&draw[0], 0, HEIGHT, WIDTH, HEIGHT);
    // Second buffer
    SetDefDispEnv(&disp[1], 0, HEIGHT, WIDTH, HEIGHT);
    SetDefDrawEnv(&draw[1], 0, 0, WIDTH, HEIGHT);

    draw[0].isbg = 1;               // Enable clear
    setRGB0(&draw[0], 10, 0, 20);   // Set clear color (dark purple)
    draw[1].isbg = 1;
    setRGB0(&draw[1], 10, 0, 20);
    
    FntLoad(960, 0);
    // Create the text stream
    FntOpen(0, 10, 320, 224, 0, 100);

    init_stars(); // Initialize the first "layer" of stars

    while(1) {

        // Printing the text
        FntPrint("PS1 STAR RENDER IS WORKING!\n");
        FntFlush(-1);

        ClearOTagR(ot[db], OTLEN); // Clear ordering table
        draw_stars();

        // Update the display
        display();
        
    }
    
    return 0;
}
