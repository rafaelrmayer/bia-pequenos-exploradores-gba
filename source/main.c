/* Bia e os Pequenos Exploradores - GBA Edition
 * Prototype v0.1. Original pixel graphics and physics.
 * Copyright (c) 2026 Rafael Ricardo Mayer.
 */
#include <stdint.h>
#include <stdbool.h>

#define W 240
#define H 160
#define GROUND 136
#define FX 256
#define COL(r,g,b) ((uint16_t)((r) | ((g)<<5) | ((b)<<10)))
#define VRAM ((volatile uint16_t*)0x06000000)
#define REG_DISPCNT (*(volatile uint16_t*)0x04000000)
#define REG_VCOUNT (*(volatile uint16_t*)0x04000006)
#define REG_KEYINPUT (*(volatile uint16_t*)0x04000130)
#define MODE3 3
#define BG2 0x0400
#define LEFT  (1<<5)
#define RIGHT (1<<4)
#define A     (1<<0)
#define B     (1<<1)
#define START (1<<3)

/* Store the 75 KiB background in EWRAM (256 KiB), not IWRAM (32 KiB). */
static uint16_t background[W*H] __attribute__((section(".ewram")));
static int32_t fox_x = 25*FX;
static int32_t fox_y = (GROUND-20)*FX;
static int32_t fox_vy = 0;
static unsigned int jumps = 0;
static uint16_t previous_keys = 0;
static int prev_x=25, prev_y=GROUND-20;

static const uint16_t SKY = COL(31,26,29);
static const uint16_t PINK = COL(31,17,23);
static const uint16_t PINK_DARK = COL(27,10,17);
static const uint16_t BRANCH = COL(18,11,9);
static const uint16_t GROUND_COLOR = COL(16,24,14);
static const uint16_t FOX = COL(31,20,8);
static const uint16_t CREAM = COL(31,28,21);
static const uint16_t SCARF = COL(8,22,13);

static void dot(uint16_t *buf,int x,int y,uint16_t color) {
    if ((unsigned)x<W && (unsigned)y<H) buf[y*W+x]=color;
}
static void rectangle(uint16_t* buf,int x,int y,int width,int height,uint16_t color) {
    int x0=x<0?0:x, y0=y<0?0:y;
    int x1=x+width>W?W:x+width, y1=y+height>H?H:y+height;
    for(int py=y0;py<y1;py++) for(int px=x0;px<x1;px++) buf[py*W+px]=color;
}
static void blob(uint16_t* buf,int cx,int cy,int rx,int ry,uint16_t color) {
    for(int y=-ry;y<=ry;y++) for(int x=-rx;x<=rx;x++) {
        if(x*x*ry*ry+y*y*rx*rx<=rx*rx*ry*ry) dot(buf,cx+x,cy+y,color);
    }
}
static void tree(int x,int y,int variant) {
    rectangle(background,x-2,y,5,GROUND-y+2,BRANCH);
    blob(background,x-13,y+1,15,10,PINK_DARK);
    blob(background,x+11,y-8,16,11,PINK);
    blob(background,x-3,y-15,17,11,PINK);
    blob(background,x+4,y-3,17,10,variant ? COL(31,20,25):COL(31,18,23));
    for(int p=0;p<6;p++) {
        int px=x-15+(p*11+variant*3)%32;
        dot(background,px,y-21+(p*7)%12,CREAM);
    }
}
static void platform(int x,int top,int width) {
    rectangle(background,x,top,width,5,GROUND_COLOR);
    rectangle(background,x,top,width,2,COL(21,29,18));
    for(int i=4;i<width;i+=16) rectangle(background,x+i,top+4,3,3,COL(14,19,11));
}
static void build_background(void) {
    for(int y=0;y<H;y++) {
        uint16_t c = y<48?SKY: (y<98?COL(31,27,29):COL(29,28,25));
        rectangle(background,0,y,W,1,c);
    }
    blob(background,198,25,20,20,COL(31,31,25));
    blob(background,205,19,17,17,SKY);
    for(int i=0;i<7;i++) {
        int x=(i*43+11)%W;
        blob(background,x,117+(i%3)*6,36,20,COL(20,27,21));
    }
    rectangle(background,0,GROUND,W,H-GROUND,COL(12,19,11));
    rectangle(background,0,GROUND,W,4,GROUND_COLOR);
    for(int i=0;i<20;i++) {
        int x=(i*37+12)%W;
        int y=GROUND+5+(i*11)%18;
        dot(background,x,y,COL(24,29,15));
        if(i%3==0) dot(background,x+1,y-2,PINK);
    }
    tree(18,88,0);
    tree(110,80,1);
    tree(225,92,0);
    platform(57,111,54);
    platform(135,87,50);
    for(int i=0;i<5;i++) {
        int x=65+i*26;
        int y=101-(i%3)*13;
        dot(background,x,y,COL(31,28,7));
        dot(background,x-1,y,COL(31,28,7));
        dot(background,x+1,y,COL(31,28,7));
        dot(background,x,y-1,COL(31,28,7));
        dot(background,x,y+1,COL(31,28,7));
    }
}
static void draw_fox(uint16_t* b,int x,int y,bool run) {
    blob(b,x+5,y+15,7,5,FOX);
    blob(b,x+3,y+12,4,4,CREAM);
    rectangle(b,x+8,y+9,8,9,FOX);
    rectangle(b,x+9,y+14,7,3,CREAM);
    rectangle(b,x+9,y+17,2,3,BRANCH);
    rectangle(b,x+14,y+17-(run?1:0),2,3,BRANCH);
    blob(b,x+11,y+7,6,6,FOX);
    rectangle(b,x+6,y+0,4,8,FOX);
    rectangle(b,x+15,y+0,3,8,FOX);
    rectangle(b,x+7,y+2,2,4,PINK);
    rectangle(b,x+16,y+2,1,4,PINK);
    rectangle(b,x+9,y+8,8,4,CREAM);
    dot(b,x+9,y+6,BRANCH);
    dot(b,x+15,y+6,BRANCH);
    dot(b,x+17,y+9,BRANCH);
    rectangle(b,x+9,y+12,8,2,SCARF);
    rectangle(b,x+14,y+13,2,3,SCARF);
    dot(b,x+12,y+3,COL(31,31,12));
}
static void restore_area(int x,int y) {
    int x0=x-2<0?0:x-2, y0=y-2<0?0:y-2;
    int x1=x+22>W?W:x+22, y1=y+23>H?H:y+23;
    for(int py=y0;py<y1;py++) for(int px=x0;px<x1;px++) VRAM[py*W+px]=background[py*W+px];
}
static bool landing_on_platform(int left,int right,int old_bottom,int new_bottom,int plat_x,int plat_y,int plat_width) {
    return old_bottom<=plat_y && new_bottom>=plat_y && right>plat_x && left<plat_x+plat_width;
}
static void tick(uint16_t held,uint16_t pressed) {
    if(held&LEFT) fox_x-=2*FX;
    if(held&RIGHT) fox_x+=2*FX;
    if(fox_x<2*FX)fox_x=2*FX;
    if(fox_x>(W-20)*FX)fox_x=(W-20)*FX;
    if(pressed&(A|B)) {
        if(jumps<2) { fox_vy=-1080; jumps++; }
    }
    int old_bottom=(fox_y/FX)+20;
    fox_vy+=63;
    if(fox_vy>1050)fox_vy=1050;
    fox_y+=fox_vy;
    int x=(int)(fox_x/FX), bottom=(int)(fox_y/FX)+20;
    if(fox_vy>=0) {
        int landing=0;
        if(old_bottom<=GROUND && bottom>=GROUND)landing=GROUND;
        if(landing_on_platform(x+4,x+17,old_bottom,bottom,57,111,54))landing=111;
        if(landing_on_platform(x+4,x+17,old_bottom,bottom,135,87,50))landing=87;
        if(landing) {
            fox_y=(landing-20)*FX;
            fox_vy=0;
            jumps=0;
        }
    }
    if((pressed&START)) {
        fox_x=25*FX;fox_y=(GROUND-20)*FX;
        fox_vy=0;jumps=0;
    }
}
static void wait_vblank(void) {
    while(REG_VCOUNT>=160){}
    while(REG_VCOUNT<160){}
}
int main(void) {
    REG_DISPCNT=MODE3|BG2;
    build_background();
    for(int i=0;i<W*H;i++) VRAM[i]=background[i];
    draw_fox((uint16_t*)VRAM,prev_x,prev_y,false);
    while(true) {
        wait_vblank();
        uint16_t held=(uint16_t)(~REG_KEYINPUT)&0x3ff;
        uint16_t pressed=held&~previous_keys;
        previous_keys=held;
        tick(held,pressed);
        int x=fox_x/FX,y=fox_y/FX;
        restore_area(prev_x,prev_y);
        draw_fox((uint16_t*)VRAM,x,y,(held&(LEFT|RIGHT))!=0);
        prev_x=x;prev_y=y;
    }
    return 0;
}
