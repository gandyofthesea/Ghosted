#include <genesis.h>
#include <image.h>
#define screenWidth = 320;
#define screenHeight = 240;
#define MODE_LOGO 0
#define MODE_MENU 1
#define MODE_GAME 2
#define MODE_OVER 3
#define LEVEL_1 0
#define LEVEL_2 1
#define LEVEL_3 2
#define LEVEL_4 3
#define LEVEL_5 4
u16 game_mode;
u16 game_level = LEVEL_1;
bool PLAYING = FALSE;
int hscroll_offset = 0;
u16 ind = TILE_USER_INDEX;
Sprite* player;
int Y_PLAYER_POS = 170;
int X_PLAYER_POS = 140;
int Y_MOVE_POS = 170;
int X_MOVE_POS = 140;
fix32 GRAVITY = FIX32(0.8);
fix32 PLAYER_VELOCITY = FIX32(0);

static void handleInput();
static void loadLevelOne();
static void collision();
static void loadLogo();
static void loadMenu();
static void loadMode();
static void handleInput();


static void loadLevelOne()
{
        PLAYING = TRUE;
        PAL_setPalette(PAL2, SP1.palette->data, DMA);
        player = SPR_addSprite(&SP1, X_MOVE_POS, Y_MOVE_POS, TILE_ATTR(PAL2, FALSE, FALSE, FALSE));
        SPR_update();   

}
static void loadLogo() {
    VDP_clearPlane(BG_A, TRUE);
    VDP_waitDMACompletion();
    VDP_clearPlane(BG_B, TRUE);
    VDP_waitDMACompletion();

    PAL_setPalette(PAL1,  splashLogo.palette->data, 16 * 2);
    VDP_fadeIn(0, 63, splashLogo.palette->data, 20, FALSE);
    VDP_drawImageEx(BG_B, &splashLogo, TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, ind), 0, 0, FALSE, TRUE);
    waitMs(4000);
    VDP_fadeOutAll(240, TRUE);

    VDP_clearPlane(BG_A, TRUE);
    VDP_waitDMACompletion();
    VDP_clearPlane(BG_B, TRUE);
    VDP_waitDMACompletion();
    game_mode = MODE_MENU;
}

static void loadMenu() {
    u16 value = JOY_readJoypad(JOY_1);

    PAL_setPalette(PAL1,  menuBkg.palette->data, 16 * 2);
    VDP_fadeIn(0, 63, menuBkg.palette->data, 20, FALSE);
    VDP_drawImageEx(BG_B, &menuBkg, TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, ind), 0, 0, FALSE, TRUE);
    VDP_drawText("Press 'START' to play", 10, 20);

    if((value && BUTTON_START)){
        VDP_clearPlane(BG_A, TRUE);
        VDP_waitDMACompletion();
        VDP_clearPlane(BG_B, TRUE);
        VDP_waitDMACompletion();
        game_mode = MODE_GAME;
    }
}
static void loadMode() {
   
    if(game_mode == MODE_LOGO)
    {
        loadLogo();
        game_mode = MODE_MENU;
    }
    else if(game_mode == MODE_MENU)
    {
        loadMenu();
    }
    else if(game_mode == MODE_GAME)
    {
        if(game_level == LEVEL_1 && !PLAYING){
            loadLevelOne();
        }
    }
    else if(game_mode == MODE_OVER)
    {

    }
    VDP_waitVSync();
}

static void handleInput() 
{
    u16 value = JOY_readJoypad(JOY_1);
    if(value & BUTTON_LEFT)
    { 
        X_MOVE_POS -= 3;
        SPR_setHFlip(player, TRUE);
    }
    else if(value & BUTTON_RIGHT)
    {
         X_MOVE_POS += 3;
         SPR_setHFlip(player, FALSE);
    }
    if(value & BUTTON_A)
    {   if(Y_MOVE_POS > 0)
        {
            Y_MOVE_POS -= 5;
        }        
    }
    SPR_setPosition(player, X_MOVE_POS, Y_MOVE_POS);
    SPR_update();
}

static void collision() {
    if(Y_MOVE_POS >= 170)
    {
        GRAVITY = 0;
    }
    else if(Y_MOVE_POS < 170)
    {      
        GRAVITY = 4.7;
    }
     Y_MOVE_POS += GRAVITY;
     if(Y_MOVE_POS > 170){
        Y_MOVE_POS = 170;
     }
     SPR_setPosition(player,X_MOVE_POS, Y_MOVE_POS);
     SPR_update();
}
int main()
{
    game_mode = MODE_LOGO;
    SPR_init();

    while (true){
        loadMode();
        handleInput();
        collision();
        SYS_doVBlankProcess();
        char snum[5];
        intToStr(Y_MOVE_POS, snum, 1);
        VDP_drawText(snum, 28, 25);
    }

    return (0);
}