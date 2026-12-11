// mwSettings.cpp

#include "pm.h"
#include "mwSettings.h"
#include "mwSound.h"
#include "mwLog.h"
#include "mwNetgame.h"
#include "mwLogo.h"
#include "mwBottomMessage.h"
#include "mwDemoMode.h"
#include "mwDemoRecord.h"
#include "mwDisplay.h"
#include "mwFont.h"
#include "mwBitmap.h"
#include "mwBitmapTools.h"
#include "mwWidget.h"
#include "mwColor.h"
#include "mwInput.h"
#include "mwEventQueue.h"
#include "mwLoop.h"
#include "mwLevel.h"
#include "mwConfig.h"
#include "mwMiscFnx.h"
#include "mwScreen.h"
#include "mwGameMoves.h"
#include "mwCodeStats.h"
#include "mwEditorMain.h"
#include "mwGameState.h"
#include "mwHelp.h"
#include "mwLevelIcons.h"
#include "mwVisualLevel.h"
#include "mwMain.h"
#include "mwTransitions.h"
#include "mwWindowManager.h"

mwSettings mSettings;

void mwSettings::load_settings()
{
   //printf("Loading data/settings.pm\n");
   FILE *fp =fopen("data/settings.pm","rb");
   if (fp)
   {
      fread(mLog.log_types,               sizeof(mLog.log_types),               1, fp);
      fread(overlay_grid,                 sizeof(overlay_grid),                 1, fp);
      fread(mBottomMessage.filter_event,  sizeof(mBottomMessage.filter_event),  1, fp);
      fclose(fp);
      return;
   }
   else
   {
      printf("error loading data/settings.pm -- recreating\n");
      mLog.init_log_types();

      reset_overlay_settings();

      mBottomMessage.init_filter_events();
      save_settings();
   }
}

void mwSettings::save_settings()
{
   //printf("Saving data/settings.pm\n");
   FILE *fp =fopen("data/settings.pm","wb");
   if (fp)
   {
      fwrite(mLog.log_types,               sizeof(mLog.log_types),               1, fp);
      fwrite(overlay_grid,                 sizeof(overlay_grid),                 1, fp);
      fwrite(mBottomMessage.filter_event,  sizeof(mBottomMessage.filter_event),  1, fp);
      fclose(fp);
      return;
   }
   printf("Error saving data/settings.pm\n");
}


void mwSettings::reset_overlay_settings()
{
   for (int i=0; i<10; i++)
      for (int j=0; j<4; j++)
         overlay_grid[i][j] = 0;
   overlay_grid[0][1] = 1;
   number_of_debug_overlay_modes = 2;
}





void mwSettings::redraw_one_fcontrol(int x, int y, int &ya, int bts, int tc, int show_buttons, int num, int num_lines, int i, int &key, const char* nam)
{
   int xa = x+1;
   int xb = xa + 35;  // 'new' button end
   int tx = xb + 10;  // text pos padded after 'new' button
   float yo = (bts-8)/2; // text y offset so it is centered with the button
   if (num == i) al_draw_textf(mFont.pr8, mColor.pc[10], tx, ya+yo, 0, "%s set new control", nam);
   else          al_draw_textf(mFont.pr8, mColor.pc[tc], tx, ya+yo, 0, "%s %s", nam, mInput.key_names[key]);
   if ((show_buttons) && (mWidget.mButton(0, xa, xb,   1, ya+1, bts-4,    1, 2, 0, 1,   13, 0, 15, 0, 0, "new",   0))) mInput.my_readkey3(x, y, tc, bts, i, num_lines);
   al_draw_line(x-1, ya-1, xa+320, ya-1, mColor.White, 0);
   ya+=bts;
}


int mwSettings::redraw_all_fcontrols(int x, int y, int bts, int tc, int show_buttons, int num, int num_lines)
{
   int w = 320;
   int ya = y;
   int yb = ya + bts*num_lines-1;

   al_draw_filled_rectangle(x-1, y-1, x+w+1, yb, mColor.pc[13+224]); // erase background
   al_draw_rectangle       (x-1, y-1, x+w+1, yb, mColor.pc[15], 0);  // frame

   float x9 = 38;
   al_draw_line            (x+x9, y-1, x+x9, yb, mColor.pc[15], 0);  // frame
   x9 = 178;
   al_draw_line            (x+x9, y-1, x+x9, yb, mColor.pc[15], 0);  // frame


   for (int h=0; h<num_lines; h++)
   {
      if (h ==  0) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines,  0, mInput.function_key_fullscreen,      "Fullscreen      ");
      if (h ==  1) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines,  1, mInput.function_key_text_double,     "Text Double     ");
      if (h ==  2) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines,  2, mInput.function_key_debug_overlay,   "Debug Overlay   ");
      if (h ==  3) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines,  3, mInput.function_key_zoom_out,        "Zoom Out        ");
      if (h ==  4) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines,  4, mInput.function_key_zoom_in,         "Zoom In         ");
      if (h ==  5) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines,  5, mInput.function_key_speed_dec,       "Speed Decrease  ");
      if (h ==  6) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines,  6, mInput.function_key_speed_inc,       "Speed Increase  ");
      if (h ==  7) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines,  7, mInput.function_key_printscreen,     "Save Screenshot ");
      if (h ==  8) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines,  8, mInput.function_key_fakekey,         "Fake Key Mode   ");
      if (h ==  9) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines,  9, mInput.function_key_force_save,      "Force Save      ");
      if (h == 10) redraw_one_fcontrol(x, y, ya, bts, tc, show_buttons, num, num_lines, 10, mInput.function_key_init_background, "Init Redraw     ");
   }
   return ya;
}

void mwSettings::redraw_one_control(int x, int y, int &ya, int bts, int tc, int show_buttons, int num, int i, int &key, const char* nam)
{
   int xa = x+1;
   int xb = xa + 35;  // 'new' button end
   int tx = xb + 10;  // text pos padded after 'new' button
   float yo = (bts-8)/2; // text y offset so it is centered with the button
   if (num == i) al_draw_textf(mFont.pr8, mColor.pc[10], tx, ya+yo, 0, "%s set new control", nam);
   else          al_draw_textf(mFont.pr8, mColor.pc[tc], tx, ya+yo, 0, "%s %s", nam, mInput.key_names[key]);
   if ((show_buttons) && (mWidget.mButton(0, xa, xb,   1, ya+1, bts-4,    1, 2, 0, 1,   13, 0, 15, 0, 0, "new",   0))) mInput.my_readkey2(x, y, tc, bts, i);
   al_draw_line(x-1, ya-1, xa+240, ya-1, mColor.White, 0);
   ya+=bts;
}

int mwSettings::redraw_all_controls(int x, int y, int bts, int tc, int show_buttons, int num)
{
   int ya = y;

   al_draw_filled_rectangle(x-1, y-1, x+241, ya + bts*7-1, mColor.pc[13+224]); // erase background
   al_draw_rectangle       (x-1, y-1, x+241, ya + bts*7-1, mColor.pc[15], 0);  // frame

   float x9 = 38;
   al_draw_line            (x+x9, y-1, x+x9, ya + bts*7-1, mColor.pc[15], 0);  // frame
   x9 = 89;
   al_draw_line            (x+x9, y-1, x+x9, ya + bts*7-1, mColor.pc[15], 0);  // frame


   redraw_one_control(x, y, ya, bts, tc, show_buttons, num, 0, mLevel.mPlayer.loc[0].up_key,    "Up   ");
   redraw_one_control(x, y, ya, bts, tc, show_buttons, num, 1, mLevel.mPlayer.loc[0].down_key,  "Down ");
   redraw_one_control(x, y, ya, bts, tc, show_buttons, num, 2, mLevel.mPlayer.loc[0].left_key,  "Left ");
   redraw_one_control(x, y, ya, bts, tc, show_buttons, num, 3, mLevel.mPlayer.loc[0].right_key, "Right");
   redraw_one_control(x, y, ya, bts, tc, show_buttons, num, 4, mLevel.mPlayer.loc[0].jump_key,  "Jump ");
   redraw_one_control(x, y, ya, bts, tc, show_buttons, num, 5, mLevel.mPlayer.loc[0].fire_key,  "Fire ");
   redraw_one_control(x, y, ya, bts, tc, show_buttons, num, 6, mLevel.mPlayer.loc[0].menu_key,  "Menu ");

   return ya;
}

void mwSettings::cfp_draw_player(int pco, int x, int y)
{
   al_draw_bitmap(mBitmap.player_tile[pco][1], x, y, 0 );
   al_draw_text(mFont.pr8, mColor.pc[pco], x+22, y+7, 0, mColor.color_name[pco]);
}

int mwSettings::cfp_draw_line(int xa, int xb, int ya, int line_spacing, int col)
{
   ya+=line_spacing;
   al_draw_line(xa, ya, xb, ya, mColor.pc[col], 1);
   ya+=line_spacing;
   return ya;
}

void mwSettings::cfp_4tog(int xa, int xb, int &ya, int bts, int tc, int fc, int line_spacing, int index, const char * name)
{
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);
   ya -=7;
   al_draw_text(mFont.pr8, mColor.pc[tc], xa, ya, 0, name);
   for (int i=0; i<4; i++)
      mWidget.mCheckBox(0, xb-86+(i*24), xb-72+(i*24), 1, ya, bts, 0, overlay_grid[index][i], "", 15, 15, 0);
}

void mwSettings::draw_tab(struct settings_tab st[], int p, int col, int text_color)
{
   int s = 2; // slant
   float v[4][2] = {0};
   v[0][0] = st[p].x1+s;  v[0][1] = st[p].y1; // ul
   v[1][0] = st[p].x1;    v[1][1] = st[p].y2; // ll
   v[2][0] = st[p].x2;    v[2][1] = st[p].y2; // lr
   v[3][0] = st[p].x2-s;  v[3][1] = st[p].y1; // ur
   int bc = col+192; if (bc > 256) bc = 0; //  tab background color
   al_draw_filled_polygon(*v, 4, mColor.pc[bc]);
   al_draw_polygon(*v, 4, ALLEGRO_LINE_JOIN_ROUND, mColor.pc[col], 1.0, 0);
   al_draw_text(mFont.pr8, mColor.pc[text_color], st[p].x1+4, st[p].y1+3, 0, st[p].title);
}


int mwSettings::settings_pages_redraw(int disable_input)
{
   for (int i=0; i<20; i++) st[i].show = 0; // all off
   for (int i=0; i<9; i++ ) st[i].show = 1; // always on

   st[1].show = 0; // tab 'mode' is not used

   if (show_advanced)
   {
      for (int i=10; i<14; i++) st[i].show = 1;
      if (show_debug)
         for (int i=16; i<19; i++) st[i].show = 1;
   }

   // if current page is not shown, change to page 0
   if (!st[current_page].show) current_page = 0;

   // set width and x positions
   cf_w = 400;
   cf_x1 = (mDisplay.SCREEN_W - cf_w)/2;
   cf_x2 = cf_x1 + cf_w;

   // set page x size, this has to go before the tab size
   cfp_x1 = cf_x1 + frame_width;
   cfp_x2 = cf_x2 - frame_width;
   cfp_txc = cfp_x1 + (cfp_x2 - cfp_x1) / 2;

   // figure out the title height
   int bx, by, bw, bh;
   al_get_text_dimensions(mFont.pr8, title, &bx, &by, &bw, &bh);
   float title_h = bh + 8;


   // figure out the tabs height

   // iterate through all the tabs, determine width and position
   int next_x1 = cfp_x1+1; // start at page x1;
   int next_y2 = 0;        // we don't know where are going to start yet, so do them at offset 0
   for (int i=0; i<num_pages; i++)
   {
      if (st[i].show)
      {
         st[i].x1 = next_x1;

         st[i].y2 = next_y2;
         int bx, by, bw, bh; // set size of tab based on text size
         al_get_text_dimensions(mFont.pr8, st[i].title, &bx, &by, &bw, &bh);
         bh = 8 + 5; // force 8 because with descender, text height is sometimes different and things don't line up
         bw += 8;

         if ((st[i].x1 + bw) > cfp_x2) // time for a new line
         {
            st[i].y2 -= bh;      // raise y2 one line
            st[i].x1 = cfp_x1+1; // reset x1
         }

         st[i].y1 = st[i].y2 - bh; // y1 is above (less than) y2
         st[i].x2 = st[i].x1 + bw; // x2 is to the right (greater than) x1

         // advance to next
         next_x1 = st[i].x2 + 1; // x1 of next tab is x2 of this tab plus pad
         next_y2 = st[i].y2;     // y2 of next tab is the same y2 as this tab

      }
   }

   int tabs_h = 8 - (next_y2-bh); // find the height of the last tab

   int page_h = 360;  // fixed page height

   cf_h = page_h + tabs_h + title_h + frame_width*2;

   cf_y1 = 32;  // or just line up under Main Title

   cf_y2 = cf_y1 + cf_h;

   if (cf_y2 > mDisplay.SCREEN_H)     // if bottom is past bottom of screen
   {
      cf_y2 = mDisplay.SCREEN_H;      // bottom is bottom of screen
      cf_y1 = cf_y2 - cf_h;

      if (cf_y1 < 0)         // if top is past top of screen
      {
         cf_y1 = 0;          // top is top of screen
         cf_y2 = cf_y1 + cf_h;
      }
   }

   fc = mLevel.mPlayer.syn[0].color; // frame color

   al_show_mouse_cursor(mDisplay.display);
   al_set_target_backbuffer(mDisplay.display);
   al_flip_display();
   al_clear_to_color(al_map_rgb(0, 0, 0));
   mScreen.frame_and_title();

   // wait for timer event menu_update
   while (!mEventQueue.menu_update) mEventQueue.proc(1);
   mEventQueue.menu_update = 0;


   // figure out the title size
   al_get_text_dimensions(mFont.pr8, title, &bx, &by, &bw, &bh);
   float title_w = bw + 12;
   float title_x1 = cf_x1 + (cf_w - title_w) / 2;
   float title_x2 = title_x1 + title_w;
   float title_xc = title_x1 + title_w / 2;

   float title_y1 = cf_y1 + frame_width/2-1;
   float title_y2 = title_y1 + title_h;
   float title_ty = 0.5 + title_y1 + (title_h - bh) / 2;

   // set the bottom of the tab area, where the tabs will start and extend upwards
   cfp_y1 = cf_y1 + tabs_h + title_h;

   al_draw_filled_rectangle(cf_x1, cf_y1, cf_x2, cf_y2, mColor.pc[fc+224]); // erase everything


   // frame everything
   for (int a=0; a<frame_width; a++)
      al_draw_rounded_rectangle(cf_x1+a, cf_y1+a, cf_x2-a, cf_y2-a, 4, 4, mColor.pc[fc+a*48], 1.5);

   // frame from top of page to top of window, this is here to draw under the tabs
   for (int a=0; a<frame_width; a++)
      al_draw_rounded_rectangle(cf_x1+a, cf_y1+a, cf_x2-a, cfp_y1-a+3, 4, 4, mColor.pc[fc+a*48], 1.5);

   // frame and draw title, this needs to go on top of previous frame
   for (int a=0; a<frame_width; a++)
      al_draw_rounded_rectangle(title_x1+a, title_y1+a, title_x2-a, title_y2-a, 4, 4, mColor.pc[fc+a*48], 1.5);
   al_draw_text(mFont.pr8, mColor.pc[tc], title_xc, title_ty, ALLEGRO_ALIGN_CENTER | ALLEGRO_ALIGN_INTEGER, title);

   int xa = title_xc+46;
   int ya = title_ty;
   mWidget.mCheckBox(0, xa, xa+80, 1, ya, 10, 0,  show_advanced, "Advanced", tc, tc, disable_input);

   if (show_advanced)
   {
      xa += 88;
      mWidget.mCheckBox(0, xa, xa+80, 1, ya, 10, 0,  show_debug, "Debug", tc, tc, disable_input);
   }

   // draw and process tabs
   int mouse_on_tab = -1;
   for (int i=0; i<num_pages; i++)
   {
      if (st[i].show)
      {
         st[i].y1 += cfp_y1; // adjust y values to top of page
         st[i].y2 += cfp_y1;
         if ((!disable_input) && (mInput.mouse_x > st[i].x1) && (mInput.mouse_x < st[i].x2) && (mInput.mouse_y > st[i].y1) && (mInput.mouse_y < st[i].y2)) mouse_on_tab = i;
         draw_tab(st, i, fc+128, tc+128); // draw the tab
      }
   }

   draw_tab(st, current_page, fc, tc); // draw the current tab on top
   if (mouse_on_tab != -1)
   {
      draw_tab(st, mouse_on_tab, fc, tc); // draw the tab the mouse is on
      if (mInput.mouse_b[1][0])
      {
         while (mInput.mouse_b[1][0]) mEventQueue.proc(1);
         current_page = mouse_on_tab;
         mConfig.save_config();
      }
   }

   // frame page
   for (int a=0; a<frame_width; a++)
      al_draw_rounded_rectangle(cf_x1+a, cfp_y1+a, cf_x2-a, cf_y2-a, 4, 4, mColor.pc[fc+a*48], 1.5);


   if (current_page == 0)  page_main();
   //if (current_page == 1)  page_mode();
   if (current_page == 2)  page_controls();
   if (current_page == 3)  page_controls2();
   if (current_page == 4)  page_netgame();
   if (current_page == 5)  if (page_demo(disable_input)) return 1;
   if (current_page == 6)  page_bottom_msg(disable_input);
   if (current_page == 7)  page_stats();
   if (current_page == 8)  page_transitions();
   if (current_page == 10) page_viewport();
   if (current_page == 11) page_overlay();
   if (current_page == 12) page_double();
   if (current_page == 13) page_speed();
   if (current_page == 16) page_info();
   if (current_page == 17) if (page_log()) return 1;
   if (current_page == 18) page_misc();

   return 0;

}


void mwSettings::settings_pages(int set_page)
{
   // printf("settings\n");


   // if esc is pressed on entry, wait for release
   while (mInput.key[ALLEGRO_KEY_ESCAPE][0]) mEventQueue.proc(1);

   if (set_page != -1) current_page = set_page;


   sprintf(st[0].title,  "Main");
   //sprintf(st[1].title,  "Mode");
   sprintf(st[2].title,  "Controls");
   sprintf(st[3].title,  "Controls 2");
   sprintf(st[4].title,  "Netgame");
   sprintf(st[5].title,  "Demo");
   sprintf(st[6].title,  "Message");
   sprintf(st[7].title,  "Stats");
   sprintf(st[8].title,  "Transitions");

   sprintf(st[10].title,  "Viewport");
   sprintf(st[11].title,  "Overlay");
   sprintf(st[12].title,  "Double");
   sprintf(st[13].title,  "Speed");

   sprintf(st[16].title,  "Info");
   sprintf(st[17].title,  "Logging");
   sprintf(st[18].title,  "misc");


   int quit = 0;
   while (!quit)
   {
      if (settings_pages_redraw(0)) return;

      if (mInput.key[ALLEGRO_KEY_ESCAPE][0])
      {
         while (mInput.key[ALLEGRO_KEY_ESCAPE][0]) mEventQueue.proc(1);
         quit = 1;
      }

      if (mInput.mouse_b[2][0])
      {
         while (mInput.mouse_b[2][0]) mEventQueue.proc(1);
         quit = 1;
      }
   }

   // reset bottom message test list, if created
   if (mBottomMessage.test_mode_list_created) mBottomMessage.initialize();

   al_hide_mouse_cursor(mDisplay.display);
   mConfig.save_config();
   mLoop.state[0] = PM_PROGRAM_STATE_MENU;
}








// ---------------------------------------------------------------
//  0 - Main
// ---------------------------------------------------------------
void mwSettings::page_main()
{
   int line_spacing = 8;
   //line_spacing += mLoop.pct_y;
   int tc = 15;  // text color
   int fc = 13;  // frame color
   int xa = cfp_x1 + 40;
   int xb = cfp_x2 - 40;
   int bts = 20; // button spacing
   //bts += mLoop.pct_y;

   int ya = cfp_y1+10+line_spacing;

//         char* pname = "Main Settings";
//         int tl = strlen(pname)*4+2;
//         al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, pname);
//         ya = cfp_draw_line(cfp_txc-tl, cfp_txc+tl, ya+4, 8, tc);


   int old_mcm = mMain.classic_mode;
//   mWidget.toggle(xa, ya, xa + 220, bts,  0,0,0,0,  0,0,0,0, 1,0,0,0, mMain.classic_mode, "Game Mode: Story Mode", "Game Mode: Classic Mode", 15, 15, 13, 9);

   mWidget.mButtonToggle(0, xa, xa+220,  1, ya, bts-2,    1, 2, 0, 0,     0, 0, mMain.classic_mode, 0, 1, "Game Mode: Story Mode", "Game Mode: Classic Mode", 13, 9, 15, 15, 0, 0, 0);


   if (mWidget.mButton(0, xb-60, xb,   ya, bts,    1, 2, 0, 1,   3, 0, 15, 0, 0, "Help",   0)) mHelp.help("Game Mode");


   if (old_mcm != mMain.classic_mode)
   {
      if (mMain.classic_mode == 0) // just changed to story mode
      {
         mLevel.set_start_level(1); // make sure we are on overworld
      }

      mScreen.set_map_var();

   }

   ya += line_spacing;
   xa = cfp_x1 + 10;
   xb = cfp_x2 - 10;


   // ---------------------------------------
   // player color
   // ---------------------------------------
   fc = mLevel.mPlayer.syn[0].color;
   int frame_y1 = ya;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, fc);

   ya+=7;
   al_draw_text(mFont.pr8, mColor.pc[tc], xa,     ya, 0, "Current player color:");
   cfp_draw_player(mLevel.mPlayer.syn[0].color,  xa+180, ya-7);

   ya+=13;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, fc);

   int px1 = 0;
   int py1 = 0;
   int spacing = 76;
   for (int i=1; i<16; i++)
   {
      cfp_draw_player(i, xa+px1, ya+py1);
      if ( (mInput.mouse_x > (xa + px1)) && (mInput.mouse_x < (xa + px1 + spacing)) && (mInput.mouse_y > (ya + py1)) && (mInput.mouse_y < (ya + py1 +22)) && (mInput.mouse_b[1][0]))
      {
         while (mInput.mouse_b[1][0]) mEventQueue.proc(1);
         mLevel.mPlayer.syn[0].color = i;
         mConfig.save_config(PM_CFG_SAVE_LOCAL_PLAYER_COLOR);
      }
      px1 += spacing;
      if (px1 > (spacing * 4))
      {
         px1 = 0;
         py1 += 22;
      }
   }
   ya+=64;

   al_draw_line(cfp_x1+4, frame_y1+line_spacing, cfp_x1+4, ya+line_spacing, mColor.pc[fc], 1 ); // draw the sides of the frame first
   al_draw_line(cfp_x2-4, frame_y1+line_spacing, cfp_x2-4, ya+line_spacing, mColor.pc[fc], 1 );
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, fc);




   // section with: sound, splash screen, message, demo
   fc = 13;
   frame_y1 = ya;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, fc);


   // ---------------------------------------
   // sound
   // ---------------------------------------
   int x1a = cfp_x1 + 10;
   int x1b = x1a + 60;
   int old_sound_on = mSound.sound_on;
   mWidget.mCheckBox(0, x1a, x1b, 1, ya, bts-2, 0,  mSound.sound_on, "Sound", tc, tc, 0);

   if ((old_sound_on == 0) && (mSound.sound_on == 1)) mSound.load_sound();

   int sc = 13;
   int dim = 0;
   if (!mSound.sound_on) dim = 128;

   int old_se_scaler = mSound.se_scaler;
   x1a = x1b + 12;
   x1b = x1a + 140;
   mWidget.mSliderInt(0, x1a, x1b,  1, ya, bts-2,  2, 2, 1, 1,  sc+dim,sc+dim, 15+dim+32, 15+dim+32, 15,0, 0,  mSound.se_scaler, 9, 0, 1, "Sound Effects:", 0, 0);
   if (old_se_scaler != mSound.se_scaler) mSound.set_se_scaler();

   int old_st_scaler = mSound.st_scaler;
   x1a = x1b + 12;
   x1b = x1a + 140;
   mWidget.mSliderInt(0, x1a, x1b,  1, ya, bts-2,  2, 2, 1, 1,  sc+dim,sc+dim, 15+dim+32, 15+dim+32, 15,0, 0,  mSound.st_scaler, 9, 0, 1, "Sound Track:", 0, 0); ya+=bts;
   if (old_st_scaler != mSound.st_scaler) mSound.set_st_scaler();

   ya -=2;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, fc);




   // ---------------------------------------
   // splash screen
   // ---------------------------------------
   x1a = cfp_x1 + 10;
   x1b = x1a + 250;
   mWidget.mCheckBox(0, x1a, x1b, 1, ya, bts-2, 0,  mLogo.show_splash_screen, "Show splash screen on startup", tc, tc, 0);

   x1a = x1b + 24+8;
   x1b = x1a + 80;

   if (mWidget.mButton(0, x1a, x1b,   ya, bts,    1, 2, 0, 1,   8, 0, tc, 0, 0, "Show now",   0))
   {
       mLogo.splash_screen();
       while (mInput.key[ALLEGRO_KEY_ESCAPE][0]) mEventQueue.proc(1);
   }
   ya -=2;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, fc);
   mWidget.mCheckBox(0, xa, xa+40, 1, ya, bts-2, 0,  mBottomMessage.display_enable, "Show bottom message display", tc, tc, 0);

   if (mWidget.mButton(0, x1a, x1b,   ya, bts,    1, 2, 0, 1,   3, 0, tc, 0, 0, "Settings",   0)) current_page = 6;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);
   mWidget.mCheckBox(0, xa, xa+40, 1, ya, bts-2, 0,  mDemoMode.config_autoplay_enabled, "Autoplay demo when idle", tc, tc, 0);


   if (mWidget.mButton(0, x1a, x1b,   ya, bts,    1, 2, 0, 1,   3, 0, tc, 0, 0, "Settings",   0)) current_page = 5;

   ya -=2;

   al_draw_line(cfp_x1+4, frame_y1+line_spacing, cfp_x1+4, ya+line_spacing, mColor.pc[fc], 1 ); // draw the sides of the frame first
   al_draw_line(cfp_x2-4, frame_y1+line_spacing, cfp_x2-4, ya+line_spacing, mColor.pc[fc], 1 );
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, fc);

   if (show_advanced)
   {
      ya+= line_spacing-4;
      if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   10, 0, tc, 0, 0, "Reset All Settings to Defaults!",   0))
      {
         al_remove_filename("pm.cfg");
         al_remove_filename("data/mW.pm");
         al_remove_filename("data/settings.pm");
         mConfig.load_config();
      }
   }
}


// ---------------------------------------------------------------
//  1 - game mode (not used)
// ---------------------------------------------------------------
void mwSettings::page_mode()
{
   int line_spacing = 12;
   //line_spacing +=  mLoop.pct_y;
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int ya = cfp_y1 + 10;
   int bts = 20;

   //bts +=  mLoop.pct_y;

   const char* pname = "Game Mode";
   int tl = strlen(pname)*4+2;
   al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, pname);
   ya = cfp_draw_line(cfp_txc-tl, cfp_txc+tl, ya+4, 8, tc);

   ya+=line_spacing;

   xa = cfp_x1 + 40;
   xb = cfp_x2 - 40;

   int old_mcm = mMain.classic_mode;
   mWidget.mButtonToggle(0, xa, xa+220,  1, ya, bts-2,    1, 2, 0, 0,     0, 0, mMain.classic_mode, 0, 1, "Game Mode: Story Mode", "Game Mode: Classic Mode", 13, 9, 15, 15, 0, 0, 0);
   if (mWidget.mButton(0, xb-60, xb,   ya, bts,    1, 2, 0, 1,   3, 0, 15, 0, 0, "Help",   0)) mHelp.help("Game Mode");


   if (old_mcm != mMain.classic_mode)
   {
      if (mMain.classic_mode == 0) // just changed to story mode
      {
         mLevel.set_start_level(1); // make sure we are on overworld
      }
   }

   xa = cfp_x1 + 10;
   xb = cfp_x2 - 10;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "This changes the entire behaviour of the game.");

   ya +=8;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   al_draw_text(mFont.pr8, mColor.pc[13], xa, ya, 0, "Story Mode:"); ya +=16;
   al_draw_text(mFont.pr8, mColor.pc[15], xa, ya, 0, "- levels are started from the overworld hub"); ya +=16;
   al_draw_text(mFont.pr8, mColor.pc[15], xa, ya, 0, "- when a level is completed, you are returned"); ya +=12;
   al_draw_text(mFont.pr8, mColor.pc[15], xa, ya, 0, "  to the overworld hub"); ya +=8;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   al_draw_text(mFont.pr8, mColor.pc[9],  xa, ya, 0, "Classic Mode:"); ya +=16;
   al_draw_text(mFont.pr8, mColor.pc[15], xa, ya, 0, "- any level can be started from the menu"); ya +=16;
   al_draw_text(mFont.pr8, mColor.pc[15], xa, ya, 0, "- when a level is completed, the next level"); ya +=12;
   al_draw_text(mFont.pr8, mColor.pc[15], xa, ya, 0, "  is started automatically"); ya +=16;
   al_draw_text(mFont.pr8, mColor.pc[15], xa, ya, 0, "- the level editor is available on the menu"); ya +=8;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   if ((show_advanced) && (!mMain.classic_mode))
   {
      if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   3, 0, 15, 0, 0, "Unlock all levels",   0)) mLevel.unlock_all_levels_and_areas();


//      if (mWidget.buttont(xa+100, ya, xb-100, bts, 0,0,0,0,  0, 8,15, 0,  1,0,1,0, "Unlock all levels")) mLevel.unlock_all_levels();
      al_set_target_backbuffer(mDisplay.display);
      ya +=8;
      al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "All areas and levels will be unlocked."); ya +=8;
      ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

      al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "See 'Stats' tab for more..."); ya +=8;
   }
}










// ---------------------------------------------------------------
//  2 - controls
// ---------------------------------------------------------------
void mwSettings::page_controls()
{
   int tc = 15;  // text color
   int bts = 20; // button spacing
   //bts += mLoop.pct_y;
   //int line_spacing = 18;
   //line_spacing +=  mLoop.pct_y;
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int ya = cfp_y1 + 10;

   al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Game Controls");
   ya = cfp_draw_line(xa-6, xb+6, ya, 12, 15);

   int kw = 240; // width of the key display
   int kx = cfp_x1 + ((cfp_x2-cfp_x1) - kw) / 2; // x pos of key display so its is centered on page
   ya = redraw_all_controls(kx, ya, bts, tc, 1, -1);

   int bw = 280; // button width
   xa = cfp_x1 + ((cfp_x2-cfp_x1) - bw) / 2;
   xb = xa + bw;

   int ty1 = ya;

   ya+=12;

   if (mWidget.mButton(0, xa, xb,   ya, bts,    1, 2, 0, 1,   12, 0, 15, 0, 0, "Prompt to set all new controls",   0)) mInput.get_all_keys(kx, ya, tc, bts);

   int gc = 11;

   bw = 200; // button width
   xa = cfp_x1 + ((cfp_x2-cfp_x1) - bw) / 2;
   xb = xa + bw;

   ya += 12;

   if (mWidget.mButton(0, xa, xb,   ya, bts,    1, 2, 0, 1,   gc, 0, 15, 0, 0, "Set all to joystick 1",   0)) mInput.set_controls_to_custom_sets(1);
   if (mWidget.mButton(0, xa, xb,   ya, bts,    1, 2, 0, 1,   gc, 0, 15, 0, 0, "Set all to joystick 2",   0)) mInput.set_controls_to_custom_sets(2);
   if (mWidget.mButton(0, xa, xb,   ya, bts,    1, 2, 0, 1,   gc, 0, 15, 0, 0, "Set all to arrow keys",   0)) mInput.set_controls_to_custom_sets(3);
   if (mWidget.mButton(0, xa, xb,   ya, bts,    1, 2, 0, 1,   gc, 0, 15, 0, 0, "Set all to IJKL",         0)) mInput.set_controls_to_custom_sets(4);
   if (mWidget.mButton(0, xa, xb,   ya, bts,    1, 2, 0, 1,   gc, 0, 15, 0, 0, "Set all to WSAD",         0)) mInput.set_controls_to_custom_sets(5);

   ya += 12;
   xa = cfp_x1 + 40;
   xb = cfp_x2 - 40;
   int xw4 = (xb - xa)/2;

   xb = xa+xw4-10;

   if (mWidget.mButton(0, xa, xb,   1, ya, bts-2,    1, 2, 0, 1,   14, 0, 15, 0, 0, "Test controls",         0))
   {
      al_draw_filled_rectangle(cf_x1+10, ty1, cf_x2-10, cf_y2-10, mColor.pc[fc+224]); // erase everything
      mInput.test_keys(cfp_x1 + (cfp_x2-cfp_x1) / 2, ya-bts*8);
   }

   xa += xw4; xb = xa+xw4-10;
   if (mWidget.mButton(0, xa, xb,   ya, bts,    1, 2, 0, 1,   10, 0, 15, 0, 0, "Controls Help",         0)) mHelp.help("Game Controls");
}


// ---------------------------------------------------------------
//  3 - Controls 2 (Function Keys)
// ---------------------------------------------------------------
void mwSettings::page_controls2()
{
   int line_spacing = 12;
   //line_spacing +=  mLoop.pct_y;
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int ya = cfp_y1 + 10;
   int bts = 24;
   // bts += mLoop.pct_y;
   int tc = 13;

   int last_control = 8;

   if (show_advanced) last_control = 11;

   al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Function Keys");
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, 15);

   ya = redraw_all_fcontrols(xa+24, ya, bts, tc, 1, -1, last_control);
   ya += line_spacing;

   if (mWidget.mButton(5, cfp_txc, 20,   1, ya, bts-2,    1, 2, 0, 1,   11, 0, 15, 0, 0, "Reset all to defaults",         0))
   {
      mInput.function_key_fullscreen      = ALLEGRO_KEY_F12;
      mInput.function_key_text_double     = ALLEGRO_KEY_F11;
      mInput.function_key_debug_overlay   = ALLEGRO_KEY_F10;
      mInput.function_key_zoom_out        = ALLEGRO_KEY_F5;
      mInput.function_key_zoom_in         = ALLEGRO_KEY_F6;
      mInput.function_key_speed_dec       = ALLEGRO_KEY_F7;
      mInput.function_key_speed_inc       = ALLEGRO_KEY_F8;
      mInput.function_key_printscreen     = 0;
      mInput.function_key_fakekey         = 0;
      mInput.function_key_force_save      = 0;
      mInput.function_key_init_background = 0;
   }
}




// ---------------------------------------------------------------
//  4 - netgame
// ---------------------------------------------------------------
void mwSettings::page_netgame()
{
   int line_spacing = 7;
   int section_spacing = 16;
   //line_spacing +=  mLoop.pct_y;
   int fc = 8;
   int tc = 13;
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int ya = cfp_y1 + 4 + line_spacing;
   int bts = 16;


   // server name section
   mwRect<int> srect = mwRect<int>::fromX1Y1X2Y2(cfp_x1+4, ya, cfp_x2-4, ya+24+line_spacing*3);
   srect.draw_rectangle(mColor.pc[fc], 1);
   ya += line_spacing;
   al_draw_text(mFont.pr8, mColor.pc[15], xa, ya+2, 0, "Server:");
   if (mWidget.mButton(3, xa+58, 0,   1, ya, 12,   0, 0, 3, 3,   0, 15, 15,  10, 0, mNetgame.server_address, 0)) mMiscFnx.edit_string_simple(xa+58, ya, mNetgame.server_address, sizeof(mNetgame.server_address) );
   ya+=16 + line_spacing;
   al_draw_text(mFont.pr8, mColor.pc[tc], xa, ya, 0, "Clients require the Server's Name or IP");

   ya = srect.y2 + section_spacing;


   // player name section
   mwRect<int> nrect = mwRect<int>::fromX1Y1X2Y2(cfp_x1+4, ya, cfp_x2-4, ya+50+line_spacing*5);
   nrect.draw_rectangle(mColor.pc[fc], 1);
   ya += line_spacing;

   al_draw_text( mFont.pr8, mColor.pc[15], xa, ya+2, 0, "Player Name:");
   if (mWidget.mButton(3, xa+98, 0,   1, ya, 12,   0, 0, 3, 3,   0, 15, 15,  10, 0, mLevel.mPlayer.syn[0].name, 0)) mMiscFnx.edit_string_simple(xa+98, ya, mLevel.mPlayer.syn[0].name, 8);
   ya+=20;
   al_draw_text(mFont.pr8, mColor.pc[tc], xa, ya, 0, "Optional. Shown in netgame. (max 8 char)");
   ya+=8;

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, fc);
   al_draw_text(mFont.pr8, mColor.pc[15], xa, ya, 0, "Show player name above players head.");
   ya += 8 + line_spacing;
   mWidget.mButtonCustom(0, xa, xa+220, 1, ya, bts-2, 1, 2, 0, 1,   12, 0, 15, 0, 0, 1017, mLevel.mPlayer.loc[0].name_display, 0, 0, 0);

   ya = nrect.y2 + section_spacing;


   // pvp section
   mwRect<int> prect = mwRect<int>::fromX1Y1X2Y2(cfp_x1+4, ya, cfp_x2-4, ya+96+line_spacing*6);
   prect.draw_rectangle(mColor.pc[fc], 1);
   ya += line_spacing;

//   mWidget.togglec(xa, ya, xb, bts,  0,0,0,0,  0, 0, 0, 0,  1,0,1,0, mGameState.player_vs_player_shots, "Player vs Player shots", 15, 15);

   mWidget.mCheckBox(0, xa, xb, ya, bts, 0,  mGameState.player_vs_player_shots, "Player vs Player shots", 15, 15, 0);

   al_draw_text(mFont.pr8, mColor.pc[tc], xa, ya, 0, "Do player's shots affect other players?");

   ya+=10;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, fc);

//   mWidget.togglec(xa, ya, xb, bts,  0,0,0,0,  0, 0, 0, 0,  1,0,1,0, mGameState.player_vs_self_shots, "Player vs Self shots", 15, 15);
   mWidget.mCheckBox(0, xa, xb, ya, bts, 0,  mGameState.player_vs_self_shots, "Player vs Self shots", 15, 15, 0);




   al_draw_text(mFont.pr8, mColor.pc[tc], xa, ya, 0, "Do player's shots affect themselves?");

   ya+=10;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, fc);
   ya+=4;

   mWidget.mSliderInt(0, xa, xb,  1, ya, bts-2,  2, 2, 1, 1,  12, 12, 15, 15, 15,0, 0,  mGameState.player_vs_player_shot_damage, 100, -10, 1, "Player shot damage:", 0, 0); ya+=bts;
   ya+=4;
   al_draw_text(mFont.pr8, mColor.pc[tc], xa, ya, 0, "The amount of damage player's shots do to");
   al_draw_text(mFont.pr8, mColor.pc[tc], xa, ya+10, 0, "other players and themselves.");

   ya = prect.y2 + section_spacing;

   if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   10, 0, 15, 0, 0, "Netgame Help",   0)) mHelp.help("Netgame");

}




// ---------------------------------------------------------------
//  5 - demo
// ---------------------------------------------------------------
int mwSettings::page_demo(int disable_input)
{
   int line_spacing = 13;

   // line_spacing +=  mLoop.pct_y;  pct_x

   int tc = 15;  // text color
   int fc = 13;  // frame color
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int bts = 20; // button spacing
   int ya = cfp_y1;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   fc, 0, tc, 0, 0, "Play random demo game",   disable_input)) mDemoMode.run_continuous_random();
   ya +=10;
   if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   fc, 0, tc, 0, 0, "Choose file and run saved game",   disable_input)) mDemoMode.run_single_from_settings();

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   mWidget.mCheckBox(0, xa, xb, ya, bts, 0,  mDemoMode.config_autoplay_enabled, "Autoplay random demo at program start", 15, 15, disable_input);

   ya -=4;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);


   int save_allowed = 1;

   if (mGameMoves.entry_pos == 0) save_allowed = 0;
   if (mLevel.play_level == 1) save_allowed = 0;

   if (save_allowed)
   {
      if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   14, 0, tc, 0, 0, "Save current game in progress",   disable_input)) mGameMoves.save_gm_file_select();
   }
   else
   {
      mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   15+128, 0, tc, 0, 0, "No game in progress",   disable_input);
   }

   ya +=6;

   mWidget.mCheckBox(0, xa, xb, ya, bts, 0,  mGameMoves.autosave_game_on_level_done,   "Autosave on level done", 15, 15, disable_input);
   mWidget.mCheckBox(0, xa, xb, ya, bts, 0,  mGameMoves.autosave_game_on_level_quit,   "Autosave on level quit", 15, 15, disable_input);
   mWidget.mCheckBox(0, xa, xb, ya, bts, 0,  mGameMoves.server_send_files_to_clients,  "Enable server send files to clients", 15, 15, disable_input);

   ya -=4;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   //ya -=4;
   al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "'DEMO MODE' overlay opacity");



   ya +=16;
   float old_overlay_opacity = mDemoMode.overlay_opacity;
   if (((mInput.mouse_x > xa) && (mInput.mouse_x < xb) && (mInput.mouse_y > ya) && (mInput.mouse_y < ya + bts)) || disable_input) mScreen.draw_large_text_overlay(3, 15);


   mWidget.mSliderFloat(0, xa, xb,  1, ya, bts-2,  2, 2, 1, 1,  12, 12, 15, 15, 15,0, 0,  mDemoMode.overlay_opacity, 0.4, 0, .01, "", 2, disable_input); ya+=bts;

   if (old_overlay_opacity != mDemoMode.overlay_opacity) mConfig.save_config();

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   if (show_advanced)
   {
      if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   10, 0, tc, 0, 0, "Run Demo Recording System",   disable_input))
      {
         printf("test11\n");

         mLoop.state[0] = PM_PROGRAM_STATE_DEMO_RECORD;
         return 1;
      }
   }
   return 0;
}





// ---------------------------------------------------------------
//  6 - bottom message settings
// ---------------------------------------------------------------
void mwSettings::page_bottom_msg(int draw_only)
{
   int line_spacing = 7;
//         if (show_advanced) line_spacing = 7;
//         line_spacing +=  mLoop.pct_y;
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int ya = cfp_y1 + 10;
   int bts = 16;
   int tc = 13;
   int fc = 15;

   bts = 14;

   int sbs = 8; // space between sections

   // make a test list of types of bmsg
   if (!mLevel.resume_allowed && !mBottomMessage.test_mode_list_created) mBottomMessage.create_test_mode_list();


   // redraw bottom frame to remove version that we will draw over
   int color = mLevel.mPlayer.syn[mLevel.mPlayer.active_local_player].color;
   for (int x = 0; x < BORDER_WIDTH; x++)
      al_draw_line(BORDER_WIDTH+10, (mDisplay.SCREEN_H-1-x)+0.5f, mDisplay.SCREEN_W-(BORDER_WIDTH+10), (mDisplay.SCREEN_H-1-x)+0.5f,  mColor.pc[color + (x * 16)], 1);


   mBottomMessage.display_timer = 10;
   mBottomMessage.bmsg_draw(1);

   int reload = 0;

   ya += line_spacing - 6;
   al_draw_text(mFont.pr8, mColor.pc[fc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Bottom Message Settings");

   int bmsf_y1 = ya+8;
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya+8, line_spacing, tc);

   ya -= 4;
   xb = cfp_x2 - 10;
   xa = xb - 180;


   if (mWidget.mButton(0, xa, xb,   1, ya, bts-2,    1, 2, 0, 1,   8+96, 0, 15, 0, 0, "Reset All To Defaults",   0))
   {
      for (int i=0; i<100; i++)
         mBottomMessage.filter_event[i] = 1;

      mBottomMessage.display_timer_reset_val = 3;
      mBottomMessage.num_lines = 16;
      mBottomMessage.io = 1.0;
      mBottomMessage.fo = 0.1;
      mBottomMessage.ihs = 0.5;
      mBottomMessage.ivs = 0.5;
      mBottomMessage.fhs = 0.1;
      mBottomMessage.fvs = 0.1;
      mBottomMessage.disp_player = 2;
      mBottomMessage.disp_enemy = 3;
      mBottomMessage.disp_item = 3;
      mBottomMessage.disp_health = 3;
      mBottomMessage.disp_player_text_long = 1;
      reload = 1;
   }

   xa = cfp_x1 + 10;
   xb = xa + 200;

   mWidget.mCheckBox(0, xa, xb, ya, bts, 0,  mBottomMessage.display_enable, "Show bottom messages", 15, 15, draw_only);

   ya+=line_spacing-6;
   xb = cfp_x2 - 10;

   mWidget.mStepSliderInt(0, xa, xb,   1, ya, bts,   2, 2, 1, 1,     14+96, 14+96, 15, 15, 15,0, 0,   mBottomMessage.display_timer_reset_val, 10, 0, 1, 1, 4, "Hide after x seconds:", 0, draw_only);
   ya+=bts+2;

   ya -= 6;
   al_draw_line(cfp_x1+4, bmsf_y1+line_spacing, cfp_x1+4, ya+line_spacing, mColor.pc[tc], 1 ); // draw the sides of the frame first
   al_draw_line(cfp_x2-4, bmsf_y1+line_spacing, cfp_x2-4, ya+line_spacing, mColor.pc[tc], 1 );
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);






   // -------------------------
   // line config section
   // -------------------------

   // give some space and do our own line
   int lc = 10;
   int lcw = lc+96;
   ya-=line_spacing*2+1;
   ya+=sbs;

   int lcf_y1 = ya; // save this for later when we draw frame
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, lc);


   al_draw_text(mFont.pr8, mColor.pc[lc], cfp_txc, ya-2, ALLEGRO_ALIGN_CENTER, "Line Configuration");


   ya -=4;
   xb = cfp_x2-10;
   xa = xb - 80;


   if (mWidget.mButton(0, xa, xb,   1, ya, bts-2,    1, 2, 0, 1,   lcw, 0, 15, 0, 0, "Defaults",   0))
   {
      mBottomMessage.num_lines = 16;
      mBottomMessage.io = 1.0;
      mBottomMessage.fo = 0.1;
      mBottomMessage.ihs = 0.5;
      mBottomMessage.ivs = 0.5;
      mBottomMessage.fhs = 0.1;
      mBottomMessage.fvs = 0.1;
      reload = 1;
   }


   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya+8, line_spacing, lc);

   ya-=4;
   xa = cfp_x1 + 10;
   xb = cfp_x2 - 10;
   mWidget.mSliderInt(0, xa, xb,  1, ya, bts-2,  2, 2, 1, 1,  lcw, lcw, 15, 15, 15,0, 0,  mBottomMessage.num_lines, BMSG_MAX_LINES, 1, 1, "Number of lines:", 2, draw_only); ya+=bts;
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya-6, line_spacing, lc);
   ya -=4;

   xa = cfp_x1 + 10;
   xb = cfp_x2 - 10;
   int xw4 = (xb - xa)/2;

   xb = xa+xw4-10;
   mWidget.mSliderFloat(0, xa, xb,  1, ya, bts-2,  2, 2, 1, 1,  lcw, lcw, 15, 15, 15,0, 0,  mBottomMessage.io, 1, 0, .05, "Initial Opacity:", 2, draw_only); ya+=bts;
   mWidget.mSliderFloat(0, xa, xb,  1, ya, bts-2,  2, 2, 1, 1,  lcw, lcw, 15, 15, 15,0, 0,  mBottomMessage.fo, 1, 0, .05, "Final Opacity:", 2, draw_only); ya+=bts;
   ya-=bts*2;
   xa += xw4; xb = xa+xw4-10;
   mWidget.mSliderFloat(0, xa, xb,  1, ya, bts-2,  2, 2, 1, 1,  lcw, lcw, 15, 15, 15,0, 0,  mBottomMessage.ivs, 1, 0, .05, "Initial Scale:", 2, draw_only); ya+=bts;
   mWidget.mSliderFloat(0, xa, xb,  1, ya, bts-2,  2, 2, 1, 1,  lcw, lcw, 15, 15, 15,0, 0,  mBottomMessage.fvs, 1, 0, .05, "Final Scale:", 2, draw_only); ya+=bts;

   // force horizontal and vertical scales to be the same
   mBottomMessage.ihs = mBottomMessage.ivs;
   mBottomMessage.fhs = mBottomMessage.fvs;

   ya -= 6;
   al_draw_line(cfp_x1+4, lcf_y1+line_spacing, cfp_x1+4, ya+line_spacing, mColor.pc[lc], 1 ); // draw the sides of the frame first
   al_draw_line(cfp_x2-4, lcf_y1+line_spacing, cfp_x2-4, ya+line_spacing, mColor.pc[lc], 1 );
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, lc);


   // ------------------------------
   // text / icon config section
   // ------------------------------

   // give some space and do our own line
   int tic = 11;
   int ticw = tic+96;

   ya-=line_spacing*2+1;
   ya+=sbs;

   int ticf_y1 = ya; // save this for later when we draw frame
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tic);

   al_draw_text(mFont.pr8, mColor.pc[tic], cfp_txc, ya-2, ALLEGRO_ALIGN_CENTER, "Text / Icon Configuration");

   ya -=4;

   xa = cfp_x1+10;
   xb = xa + 40;

   if (mWidget.mButton(0, xa, xb,   1, ya, bts-2,    1, 2, 0, 1,   ticw, 0, 15, 0, 0, "Min",   0))
   {
      mBottomMessage.disp_player = 0;
      mBottomMessage.disp_enemy = 0;
      mBottomMessage.disp_item = 0;
      mBottomMessage.disp_health = 3;
      mBottomMessage.disp_player_text_long = 0;
      reload = 1;
   }
   xb = cfp_x2-10;
   xa = xb - 40;

   if (mWidget.mButton(0, xa, xb,   1, ya, bts-2,    1, 2, 0, 1,   ticw, 0, 15, 0, 0, "Max",   0))
   {
      mBottomMessage.disp_player = 2;
      mBottomMessage.disp_enemy = 3;
      mBottomMessage.disp_item = 3;
      mBottomMessage.disp_health = 0;
      mBottomMessage.disp_player_text_long = 1;
      reload = 1;
   }


   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya+8, line_spacing, tic);


   ya-=4;
   int yto = (bts-11) / 2;
   xa = cfp_x1 + 20;
   xb = xa + 230;
   ALLEGRO_BITMAP *etmp = al_create_bitmap(200, 20);
   int xd = 0;

   // player display line
   if (mWidget.mButtonCustom(0, xa, xb, 1, ya, bts-2, 1, 2, 0, 1,   ticw, 0, 15, 0, 0, 1010, mBottomMessage.disp_player, 0, 0, draw_only)) reload = 1;
   al_set_target_bitmap(etmp);
   al_clear_to_color(al_map_rgba(0, 0, 0, 0));
   xd = 0;
   mBottomMessage.draw_player(0, xd);
   al_set_target_backbuffer(mDisplay.display);
   al_draw_scaled_bitmap(etmp, 0, 0, 200, 20, xb+4, ya+yto, 100, 10, 0);
   ya+=bts;

   if (mBottomMessage.disp_player) // any mode that has text
   {
      if (mWidget.mButtonCustom(0, xa, xb, 1, ya, bts-2, 1, 2, 0, 1,   ticw, 0, 15, 0, 0, 1014, mBottomMessage.disp_player_text_long, 0, 0, draw_only)) reload = 1;
      ya+=bts;
   }

   // enemy display line
   if (mWidget.mButtonCustom(0, xa, xb, 1, ya, bts-2, 1, 2, 0, 1,   ticw, 0, 15, 0, 0, 1011, mBottomMessage.disp_enemy, 0, 0, draw_only)) reload = 1;
   al_set_target_bitmap(etmp);
   al_clear_to_color(al_map_rgba(0, 0, 0, 0));
   xd = 0;
   mBottomMessage.bm_draw_enemy(6, xd);
   al_set_target_backbuffer(mDisplay.display);
   al_draw_scaled_bitmap(etmp, 0, 0, 200, 20, xb+4, ya+yto, 100, 10, 0);
   ya+=bts;

   // item display line
   if (mWidget.mButtonCustom(0, xa, xb, 1, ya, bts-2, 1, 2, 0, 1,   ticw, 0, 15, 0, 0, 1012, mBottomMessage.disp_item, 0, 0, draw_only)) reload = 1;
   al_set_target_bitmap(etmp);
   al_clear_to_color(al_map_rgba(0, 0, 0, 0));
   xd = 0;
   mBottomMessage.draw_item(mBitmap.sprite[99], "switch", 15, xd, 0, 0);
   al_set_target_backbuffer(mDisplay.display);
   al_draw_scaled_bitmap(etmp, 0, 0, 200, 20, xb+4, ya+yto, 100, 10, 0);
   ya+=bts;

   // health display line
   if (mWidget.mButtonCustom(0, xa, xb, 1, ya, bts-2, 1, 2, 0, 1,   ticw, 0, 15, 0, 0, 1013, mBottomMessage.disp_health, 0, 0, draw_only)) reload = 1;
   al_set_target_bitmap(etmp);
   al_clear_to_color(al_map_rgba(0, 0, 0, 0));
   xd = 0;
   mBottomMessage.draw_health(0, -23, xd, 0, 0);
   al_set_target_backbuffer(mDisplay.display);
   al_draw_scaled_bitmap(etmp, 0, 0, 200, 20, xb+4, ya+yto, 100, 10, 0);
   ya+=bts;

   al_destroy_bitmap(etmp);


   ya -= 6;
   al_draw_line(cfp_x1+4, ticf_y1+line_spacing, cfp_x1+4, ya+line_spacing, mColor.pc[tic], 1 ); // draw the sides of the frame first
   al_draw_line(cfp_x2-4, ticf_y1+line_spacing, cfp_x2-4, ya+line_spacing, mColor.pc[tic], 1 );
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tic);


   // --------------------------------------
   // event selection section
   // --------------------------------------


   // give some space and do our own line
   int ec = 14;
   int ecw = ec+96;
   ya-=line_spacing*2+1;
   ya+=sbs;

   int esf_y1 = ya; // save this for later when we draw frame
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, ec);


   al_draw_text(mFont.pr8, mColor.pc[ec], cfp_txc, ya-2, ALLEGRO_ALIGN_CENTER, "Event Selection");

   ya -=4;

   xa = cfp_x1+10;
   xb = xa + 68;

   if (mWidget.mButton(0, xa, xb,   1, ya, bts-2,    1, 2, 0, 1,   ecw, 0, 15, 0, 0, "All Off",   0))
   {
      for (int i=0; i<100; i++)
         mBottomMessage.filter_event[i] = 0;
      reload = 1;
   }

   xb = cfp_x2-10;
   xa = xb - 60;
   if (mWidget.mButton(0, xa, xb,   1, ya, bts-2,    1, 2, 0, 1,   ecw, 0, 15, 0, 0, "All On",   0))
   {
      for (int i=0; i<100; i++)
         mBottomMessage.filter_event[i] = 1;
      reload = 1;
   }

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya+8, line_spacing, ec);

   ya-=4;
   bts = 16;
   xa = cfp_x1 + 10;
   xw4 = (xb - xa)/5;

   xb = xa+xw4-10;

   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[20], "Key", tc, 15, draw_only)) reload = 1;
   xa += xw4; xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[22], "Door", tc, 15, draw_only)) reload = 1;
   xa += xw4; xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[23], "Exit", tc, 15, draw_only)) reload = 1;
   xa += xw4; xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[25], "Bomb", tc, 15, draw_only)) reload = 1;
   xa += xw4; xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[27], "Coin", tc, 15, draw_only)) reload = 1;
   xa += xw4; xb = xa+xw4-10;

   ya += line_spacing+8;
   xa = cfp_x1 + 10;
   xb = cfp_x2 - 10;
   xw4 = (xb - xa)/5;

   xb = xa+xw4-10;

   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[26], "Rocket", tc, 15, draw_only)) reload = 1;
   xa += xw4; xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[21], "Switch", tc, 15, draw_only)) reload = 1;
   xa += xw4; xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[12], "Damage", tc, 15, draw_only)) reload = 1;
   xa += xw4; xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[28], "Health Bonus", tc, 15, draw_only)) reload = 1;

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya+10, line_spacing, ec);

   ya -= 4;
   xa = cfp_x1 + 10;
   xb = cfp_x2 - 10;
   xw4 = (xb - xa)/3;
   xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[8], "Player Died", tc, 15, draw_only)) reload = 1;
   xa += xw4; xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[7], "Player Quit", tc, 15, draw_only)) reload = 1;
   xa += xw4; xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[6], "Player Joined", tc, 15, draw_only)) reload = 1;
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya+10, line_spacing, ec);

   ya -= 4;
   xa = cfp_x1 + 10;
   xb = cfp_x2 - 10;
   xw4 = (xb - xa)/5;
   xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[41], "Player Hurt by Enemy", tc, 15, draw_only)) reload = 1;

   xa += xw4*3; xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[42], "Enemy Killed", tc, 15, draw_only)) reload = 1;

   ya += line_spacing+8;
   xa = cfp_x1 + 10;
   xb = cfp_x2 - 10;
   xw4 = (xb - xa)/2;
   xb = xa+xw4-10;
   if (mWidget.mCheckBox(0, xa, xb, 1, ya, bts, 0,  mBottomMessage.filter_event[40], "Player Hurt by Player", tc, 15, draw_only)) reload = 1;


   ya += 10;
   al_draw_line(cfp_x1+4, esf_y1+line_spacing, cfp_x1+4, ya+line_spacing, mColor.pc[ec], 1 ); // draw the sides of the frame first
   al_draw_line(cfp_x2-4, esf_y1+line_spacing, cfp_x2-4, ya+line_spacing, mColor.pc[ec], 1 );
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, ec);

   if (reload)  mBottomMessage.test_mode_list_created = 0; // force reload

}




























// ---------------------------------------------------------------
//  7 - level stats
// ---------------------------------------------------------------
void mwSettings::page_stats()
{

   int line_spacing = 12;
   //line_spacing +=  mLoop.pct_y;
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;

   int xc = (cfp_x1 + cfp_x2)/2;

   int ya = cfp_y1 + 10;
   int bts = 16;


   // hover buttons
   mWidget.mButton(0, xa+4, xa+104,     1, ya, bts-2,    1, 2, 0, 1,   12, 0, 15, 0, 0, "Level Order",   0);
   mWidget.mButton(0, xb-104, xb-4,     1, ya, bts-2,    1, 2, 0, 1,   12, 0, 15, 0, 0, "Area Order",   0);
   mWidget.mButton(0, xa+120, xb-120,   1, ya, bts-2,    1, 2, 0, 1,   12, 0, 15, 0, 0, "Show All Stats",   0);
   if ((mInput.mouse_x > xa+4) && (mInput.mouse_x < xa+104) && (mInput.mouse_y > ya) && (mInput.mouse_y < ya + bts))
   {
      ya+=line_spacing+8;
      mLevel.show_level_stats(cfp_txc, ya, 3);
   }
   else if ((mInput.mouse_x > xb-104) && (mInput.mouse_x < xb-4) && (mInput.mouse_y > ya) && (mInput.mouse_y < ya + bts))
   {
      ya+=line_spacing+8;
      mLevel.show_level_stats(cfp_txc, ya, 2);
   }
   else if ((mInput.mouse_x > xa+120) && (mInput.mouse_x < xb-120) && (mInput.mouse_y > ya) && (mInput.mouse_y < ya + bts))
   {
      ya+=line_spacing+8;
      mLevel.show_level_stats(cfp_txc, ya, 1);
   }
   else
   {
      ya+=bts+4;
      if (mWidget.mCheckBox(5, xc, 10, 1, ya, bts, 0, mLevel.level_stats_show_level_number, "Show level numbers with names", 15, 15, 0)) mLevel.level_stats_bmp_msg_type = 0;
      ya +=12;


      mWidget.mCheckBox(5, xc, 10, 1, ya, bts, 0, mLevel.level_stats_print_to_console, "Print level stats to console ", 15, 15, 0);
      ya +=8;

      ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

      if (show_advanced)
      {
         al_set_target_backbuffer(mDisplay.display);

         if (mWidget.mButton(5, cfp_txc, 80,   ya, bts,    1, 2, 0, 1,   8, 0, 15, 0, 0, "Unlock all areas",   0)) mLevel.unlock_all_levels_and_areas();
         ya +=8;
         al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "All areas will be unlocked."); ya +=8;
         ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);



         if (mWidget.mButton(5, cfp_txc, 80,   ya, bts,    1, 2, 0, 1,   10, 0, 15, 0, 0, "Reset all level data",   0)) mLevel.reset_level_data();
         ya +=8;
         al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Warning! This will reset everything!"); ya +=16;
         al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "All achievements will be reset.");      ya +=16;
         al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "All areas and levels will be locked."); ya +=8;
         ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

         if (show_debug)
         {
            if (mWidget.mButton(5, cfp_txc, 80,   ya, bts,    1, 2, 0, 1,   11, 0, 15, 0, 0, "Play all",   0)) mDemoMode.play_all_demos_and_save_stats(cfp_txc, ya);
            ya +=8;
            al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Play all demo levels and set stats."); ya +=16;
            al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "This is used as a set of tests to see if"); ya +=16;
            al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "changes broke the existing set of demos."); ya +=16;
            al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Only used for debugging."); ya +=8;
            ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

            if (mWidget.mButton(5, cfp_txc, 80,   ya, bts,    1, 2, 0, 1,   fc, 0, tc, 0, 0, "Global Demo Tool",   0)) mDemoRecord.gdt();
            ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);


         }



      }
   }
}







// ---------------------------------------------------------------
//  8 - transitions
// ---------------------------------------------------------------
void mwSettings::page_transitions()
{

   int line_spacing = 12;
   //line_spacing +=  mLoop.pct_y;
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int ya = cfp_y1 + 10;
   int bts = 16;
   int tc = 13;

   al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Transitions");
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, 15);

   ya +=8;

   al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Smooth zoom transitions when changing levels."); ya +=16;

   ya +=8;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);
   al_draw_textf(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Transition Speed: %s", mTransitions.transition_speed_text[mGameState.transition_speed]);
   ya +=8;
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);

   if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   10, 0, 15, 0, 0, mTransitions.transition_speed_text[0], 0))   { mGameState.transition_speed = 0;  }    ya +=8;
   if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,    4, 0, 15, 0, 0, mTransitions.transition_speed_text[1], 0))   { mGameState.transition_speed = 1;  }    ya +=8;
   if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,    8, 0, 15, 0, 0, mTransitions.transition_speed_text[2], 0))   { mGameState.transition_speed = 2;  }    ya +=8;
   if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   13, 0, 15, 0, 0, mTransitions.transition_speed_text[3], 0))   { mGameState.transition_speed = 3;  }

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);
}






// ---------------------------------------------------------------
//  10 - viewport
// ---------------------------------------------------------------
void mwSettings::page_viewport()
{
   int line_spacing = 6;
   //line_spacing +=  mLoop.pct_y;
   int tc = 15;  // text color
   int fc = 13;  // frame color
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int bts = 18; // button spacing
   int ya = cfp_y1;

   ya+=4+line_spacing;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "The viewport is the visible area of the level.");
   ya+=16;

   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "The player is usually near the center");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "and the level scrolls to follow the player.");

   ya +=8;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);



   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "In Centered Mode, the player is always in");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "exact center of the screen and the level");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "scrolls with every move.");

   ya +=8;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "In Hysteresis Mode, there is an area in the");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "center of the screen where the player can");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "move without causing the level to scroll.");


   ya +=8;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);
   ya -= 2;

   ya += line_spacing;
   mWidget.mButtonToggle(0, xa+80, xb-80,  ya, bts,     0, 2, 0, 0,    0, 0, mScreen.viewport_mode, 0, 1, "Centered Mode", "Hysteresis Mode", 8, 8, 15, 15, 0, 0, 0);
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);
   ya -= 2;


   if (mScreen.viewport_mode)
   {

      mWidget.mCheckBox(0, xa, xb, ya, bts, 0, mScreen.viewport_look_up_down,                 "Move when looking up and down", tc, fc, 0);
      mWidget.mCheckBox(0, xa, xb, ya, bts, 0, mScreen.viewport_look_rocket,                  "Look ahead when riding rocket", tc, fc, 0);
      mWidget.mCheckBox(0, xa, xb, ya, bts, 0,mScreen.viewport_look_player_motion,            "Move with player motion", tc, fc, 0);
      mWidget.mCheckBox(0, xa, xb, ya, bts, 0,mScreen.viewport_look_player_facing_left_right, "Move with direction player is facing", tc, fc, 0);

      ya -= 4;
      ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);
      al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Adjust Hysteresis Area");
      ya-=4;
      mWidget.mCheckBox(0, xb-60, xb, ya, bts, 0,mScreen.viewport_show_hyst, "Show", tc, fc, 0);

      xa = cfp_x1 + 10;
      xb = cfp_x2 - 10;
      int xw4 = (xb - xa)/2;
      xb = xa+xw4-10;
      mWidget.mStepSliderFloat(0, xa, xb,  1, ya, bts,  2, 2, 1, 1,  12, 12, 15, 15, 15,0, 0,  mScreen.viewport_x_div, 1, 0.01, 0.01, 0.01, 0,  "X scale:", 0, 0);
      xa += xw4; xb = xa+xw4-10;
      mWidget.mStepSliderFloat(0, xa, xb,  1, ya, bts,  2, 2, 1, 1,  12, 12, 15, 15, 15,0, 0,  mScreen.viewport_y_div, 1, 0.01, 0.01, 0.01, 0,  "Y scale:", 0, 0);  ya+=bts+2;

      xa = cfp_x1 + 10;
      xb = cfp_x2 - 10;

      ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

      al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Show it to help with adjustment, and leave");
      ya+=12;
      al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "it on while playing to see how it works.");
      ya+=8;


      if (mScreen.viewport_show_hyst) mScreen.draw_hyst_rect();


      ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

      ya+=4;

      if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   11, 0, 15, 0, 0, "Reset all to defaults",   0))
      {
         mScreen.viewport_mode = 1;
         mScreen.viewport_show_hyst = 0;
         mScreen.viewport_x_div = 0.33;
         mScreen.viewport_y_div = 0.33;
         mScreen.viewport_look_player_motion = 0;
         mScreen.viewport_look_up_down = 1;
         mScreen.viewport_look_player_facing_left_right = 0;
         mScreen.viewport_look_rocket = 1;
      }
   }
}



// ---------------------------------------------------------------
//  11 - overlay
// ---------------------------------------------------------------
void mwSettings::page_overlay()
{
   int line_spacing = 14;
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int ya = cfp_y1 + 10;
   int bts = 10;
   int tc = 13;
   int fc = 15;



   al_draw_text(mFont.pr8, mColor.pc[fc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Debug Overlay Modes");
   ya +=4;
   int y3 = ya + line_spacing;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);
   ya -=7;

   al_draw_text(mFont.pr8, mColor.pc[tc], xb-130,     ya, 0, "Mode  0  1  2  3");
   cfp_4tog(xa, xb, ya, bts, tc, fc, line_spacing, 0, "CPU graph");
   cfp_4tog(xa, xb, ya, bts, tc, fc, line_spacing, 1, "display info");
   cfp_4tog(xa, xb, ya, bts, tc, fc, line_spacing, 2, "drawing profile timers");
   cfp_4tog(xa, xb, ya, bts, tc, fc, line_spacing, 3, "debug grid (client, server)");
   cfp_4tog(xa, xb, ya, bts, tc, fc, line_spacing, 4, "sync graph (client only)");
   cfp_4tog(xa, xb, ya, bts, tc, fc, line_spacing, 5, "sync adjust (client only");
   cfp_4tog(xa, xb, ya, bts, tc, fc, line_spacing, 6, "server debug controls (server only)");
   cfp_4tog(xa, xb, ya, bts, tc, fc, line_spacing, 7, "bandwidth stats (client, server)");
   cfp_4tog(xa, xb, ya, bts, tc, fc, line_spacing, 8, "miscellaneous");

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);


   // show which modes are inactive
   int x1 = xb-86;
   int x2 = x1 + number_of_debug_overlay_modes * 24 - 8;
   int x3 = xb+1;
   int y4 = ya - line_spacing;

   mMiscFnx.rectangle_with_diagonal_lines(x2+1, y3, x3, y4, 4, 10, 10+64, 1);
   al_draw_rectangle(x1, y3, x2, y4, mColor.pc[11], 1);
   bts = 20;
   mWidget.mStepSliderInt(0, xb-180, xb,  1, ya, bts-2,  2, 2, 1, 1,  11, 11, 15, 15, 15,0, 0,  number_of_debug_overlay_modes, 4, 2, 1, 1, 0, "Active modes:", 0, 0);// ya+=bts+4;
   if (mWidget.mButton(0, xa, xa+180,   ya, bts,    1, 2, 0, 1,   12, 0, 15, 0, 0, "Reset to Defaults",   0)) reset_overlay_settings();
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);
}


// ---------------------------------------------------------------
//  12 - double
// ---------------------------------------------------------------
void mwSettings::page_double()
{
   int line_spacing = 10;
   //line_spacing +=  mLoop.pct_y;


   int tc = 15;  // text color
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int bts = 20; // button spacing
   int ya = cfp_y1;
   int e = 9;    // normal

   ya+=5+line_spacing;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Display Transform Double is a method to");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "enlarge text. On high resolution displays");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "the text may become too small to read.");
   ya+=9;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   ya+=2;


   char msg[80];
   if (mDisplay.saved_display_transform_double == 0) sprintf(msg, "Current Mode: %d [Auto]", mDisplay.display_transform_double);
   else                                              sprintf(msg, "Current Mode: %d [Static]", mDisplay.display_transform_double);
   mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   6, 0, 15, 0, 0, msg,  1);

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);


   ya+=2;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "In auto mode, a reasonable value is set");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "automatically, depending on the current");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "screen resolution or window size.");
   ya+=12 + line_spacing;


   if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   fc, 0, tc, 0, 0, "Set to Auto Mode",  0)) mDisplay.set_saved_display_transform(0);


   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   ya+=2;

   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "In static mode you can set a permanent");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "value as well as the maximum values when");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "cycling through with the function key.");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "(See Controls 2)");
   ya+=12;

   mWidget.mStepSliderInt(0, xa+20, xb-20,  1, ya, bts-2,  2, 2, 1, 1,  7, 7, 15, 15, 15,0, 0, mDisplay.display_transform_double_max, 10, 2, 1, 1, 0, "Maximum Value:", 0, 0); ya+=bts;

   ya +=4;
   xb = xa+180;

   static int newval = mDisplay.display_transform_double;
   mWidget.mStepSliderInt(0, xa+20, xb,  1, ya, bts-2,  2, 2, 1, 1,   e, e, 15, 15, 15,0, 0, newval, mDisplay.display_transform_double_max, 1, 1, 1, 0, "New Value:", 0, 0);

   xa = xa+200;
   xb = cfp_x2 - 30;

   if (mWidget.mButton(0, xa, xb,   ya, bts,    1, 2, 0, 1,   e, 0, 15, 0, 0, "Set New Value Now",  0)) mDisplay.set_saved_display_transform(newval);
   xa = cfp_x1 + 10;
   xb = cfp_x2 - 10;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   ya +=2;

   if (mWidget.mButton(5, cfp_txc, 20,   ya, bts,    1, 2, 0, 1,   11, 0, 15, 0, 0, "Reset all to defaults",  0))
   {
      mDisplay.display_transform_double_max = 3;
      mDisplay.set_saved_display_transform(0);
      newval = mDisplay.display_transform_double;
   }
}

// ---------------------------------------------------------------
//  13 - speed
// ---------------------------------------------------------------
void mwSettings::page_speed()
{
   int line_spacing = 7;
   //line_spacing +=  mLoop.pct_y;

   int tc = 15;  // text color
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int bts = 20; // button spacing
   int ya = cfp_y1+10;

   int uc = 10;    // unlocked color
   int lc = 11+96; // locked color

   int cc = uc; // current color
   if (mLoop.speed_control_lock) cc = lc;


   al_draw_text(mFont.pr8, mColor.pc[15], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Game Speed Control"); ya+=4;

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);

   mWidget.mButtonToggle(0, cfp_x1+100, cfp_x2-100,  ya, bts,    1, 2, 0, 0,     0, 0, mLoop.speed_control_lock, 0, 1, "Speed Control Unlocked", "Speed Control Locked", uc, lc, 15, 15, 0, 0, 0);


   ya-=2;


   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);


   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "When unlocked, the speed of the game");
   ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "can be changed from the normal 40fps.");
   ya+=10;



   ya -=4;


   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);

   int adj = 0;
   if (mLoop.speed_control_lock)
   {
      adj = 1;
      mEventQueue.reset_fps_timer();
   }


   int old_frame_speed = mLoop.frame_speed;
   mWidget.mStepSliderInt(0, xa, xb,  1, ya, bts-2,  2, 2, 1, 1,    cc, cc, 15, 15, 15,0, 0,  mLoop.frame_speed, 200, 4, 1, 1, 10, "Frame Speed:", 0, adj); ya+=bts;
   if (old_frame_speed != mLoop.frame_speed) mEventQueue.adjust_fps_timer(mLoop.frame_speed);

   ya -=2;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   ya -=4;
   mWidget.mCheckBox(0, xa, xb, ya, bts, 0, mLoop.reset_frame_speed_at_program_start, "Reset Speed to Default at Program Start", tc, tc, 0);

   ya -=6;


   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);

   ya +=6;
   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);

   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "You can set the speed on this page");         ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "or use the function keys (see Controls 2)");  ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "when the game is running.");                  ya+=8;

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);


   const char * dk = mInput.key_names[mInput.function_key_speed_dec];
   const char * ik = mInput.key_names[mInput.function_key_speed_inc];

   al_draw_textf(mFont.pr8, mColor.pc[tc], xa, ya, 0, "Speed Decrease Key: %s", dk); ya+=12;
   al_draw_textf(mFont.pr8, mColor.pc[tc], xa, ya, 0, "Speed Increase Key: %s", ik); ya+=8;

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);

   al_draw_textf(mFont.pr8, mColor.pc[tc], xa, ya, 0, "              %s -1fps",    dk); ya+=8;
   al_draw_textf(mFont.pr8, mColor.pc[tc], xa, ya, 0, "       [SHFT] %s -10fps",   dk); ya+=8;
   al_draw_textf(mFont.pr8, mColor.pc[tc], xa, ya, 0, "[CTRL]        %s -100fps",  dk); ya+=8;
   al_draw_textf(mFont.pr8, mColor.pc[tc], xa, ya, 0, "[CTRL] [SHFT] %s -1000fps", dk); ya+=12;

   al_draw_textf(mFont.pr8, mColor.pc[tc], xa, ya, 0, "              %s +1fps",    ik); ya+=8;
   al_draw_textf(mFont.pr8, mColor.pc[tc], xa, ya, 0, "       [SHFT] %s +10fps",   ik); ya+=8;
   al_draw_textf(mFont.pr8, mColor.pc[tc], xa, ya, 0, "[CTRL]        %s +100fps",  ik); ya+=8;
   al_draw_textf(mFont.pr8, mColor.pc[tc], xa, ya, 0, "[CTRL] [SHFT] %s +1000fps", ik); ya+=8;

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);

   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Pressing both keys at the same"); ya+=12;
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "time resets the speed to 40fps."); ya+=8;

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);
}







// ---------------------------------------------------------------
//  16 - info
// ---------------------------------------------------------------
void mwSettings::page_info()
{
   int line_spacing = 8;
   //line_spacing +=  mLoop.pct_y;
   int tc = 15;  // text color
   //int fc = 13;  // frame color
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int bts = 20; // button spacing
   int ya = cfp_y1;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);
   al_draw_text(mFont.pr8, mColor.pc[tc], cfp_txc, ya, ALLEGRO_ALIGN_CENTER, "Sends info to the console");
   ya +=8;
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show vars",                       0)) mDisplay.show_var_sizes();
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "hostname",                        0)) printf("Local hostname:%s\n", mLoop.local_hostname);
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show bitmap flags 'tilemap'",     0)) mDisplay.show_bitmap_flags(al_get_bitmap_flags(mBitmap.stilemap));
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show bitmap flags 'M_tilemap'",   0)) mDisplay.show_bitmap_flags(al_get_bitmap_flags(mBitmap.M_stilemap));
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show pixel format 'tilemap'",     0)) mDisplay.show_pixel_format(al_get_bitmap_format(mBitmap.stilemap));
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show pixel format 'M_tilemap'",   0)) mDisplay.show_pixel_format(al_get_bitmap_format(mBitmap.M_stilemap));
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show pixel format 'display'",     0)) mDisplay.show_pixel_format(al_get_display_format(mDisplay.display));
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show display flags",              0)) mDisplay.show_display_flags(al_get_display_flags(mDisplay.display));
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show display options",            0)) mDisplay.show_display_options();
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show display orientation",        0)) mDisplay.show_display_orientation();
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show refresh rate",               0)) printf("refresh rate:%d\n", al_get_display_refresh_rate(mDisplay.display));
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show fullscreen modes",           0)) mDisplay.show_fullscreen_modes();
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show display adapters",           0)) mDisplay.show_display_adapters();
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show code statistics",            0)) mwCodeStats::run();
   if (mWidget.mButton(0, xa, xb,  ya, bts,  1, 2, 0, 1,  12, 0, 15, 0, 0, "Show RAND_MAX",                   0)) printf("RAND_MAX: %i\n", RAND_MAX);





}







// ---------------------------------------------------------------
//  17 - logging
// ---------------------------------------------------------------
int mwSettings::page_log()
{
   int line_spacing = 6;
   //line_spacing +=  mLoop.pct_y;
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int ya = cfp_y1 + 10;
   int tc = 13;
   int fc = 15;

   char msg[80];
   if (log_group == 1) sprintf(msg, "Logging Group: Network");
   if (log_group == 2) sprintf(msg, "Logging Group: Profile");
   if (log_group == 3) sprintf(msg, "Logging Group: Other");
   if (mWidget.mButton(0, xa-1,  xa+200,  1, ya, 14,    1, 2, 0, 1,   12, 0, 15, 0, 0, msg,   0)) if (++log_group > 3) log_group = 1;
   if (mWidget.mButton(0, xb-70, xb,      1, ya, 14,    1, 2, 0, 1,   12, 0, 15, 0, 0, "All Off",   0)) mLog.clear_all_log_actions();

   ya += line_spacing + 16;




//   mLog.init_log_types();



   int bfy1 = ya-1; // ypos at top of checkbox rectangles

   // draw the types for this group
   for (int i=0; i<100; i++)
      if (mLog.log_types[i].group == log_group)
      {
         mWidget.togglec_log(xa, ya, xb, 10, 1,i,tc,fc);

//         printf("draw log tog:%d \n", i);

      }


   int bfy2 = ya-1; // ypos at bottom top of checkbox rectangles

   int bfxt = xa+28;  // where text starts
   int bfxb = xa+170; // where buttons start

   int bco = 96;      // button color offset


   // 1st group of checkbox rectangles
   int c = 7;
   int bf1x1 = xa-2;
   int bf1x2 = bf1x1+10;
   int bf1x3 = (bf1x1+bf1x2)/2;
   int bf1y4 = bfy2 + 25;

   // draw a frame around checkbox rectangles
   al_draw_rectangle(bf1x1, bfy1, bf1x2, bfy2, mColor.pc[c], 1);

   // draw connecting lines
   al_draw_line( bf1x3, bfy2,  bf1x3,  bf1y4, mColor.pc[c], 1);
   al_draw_line( bf1x3, bf1y4, bfxt-2, bf1y4, mColor.pc[c], 1);

   // draw a frame for text and buttons
   al_draw_rectangle(bfxt-2, bf1y4-6, bfxb+127, bf1y4+6, mColor.pc[c], 1);

   // draw text description and buttons
   al_draw_text(mFont.pr8, mColor.pc[c], bfxt, bf1y4-4, 0, "log to file");
   ya = bf1y4-5;

   if (mWidget.mButton(0, bfxb, bfxb+56,   1, ya, 10,    1, 2, 0, 1,   c+bco, 0, 15, 0, 0, "All On",   0))
      for (int i=0; i<100; i++) if (mLog.log_types[i].group == log_group) mLog.log_types[i].action |= LOG_ACTION_LOG;
   if (mWidget.mButton(0, bfxb+62, bfxb+126,   1, ya, 10,    1, 2, 0, 1,   c+bco, 0, 15, 0, 0, "All Off",   0))
      for (int i=0; i<100; i++) if (mLog.log_types[i].group == log_group) mLog.log_types[i].action &= ~LOG_ACTION_LOG;


   // 2nd group of checkbox rectangles
   c = 6;
   int bf2x1 = xa+12;
   int bf2x2 = bf2x1+10;
   int bf2x3 = (bf2x1+bf2x2)/2;
   int bf2y4 = bfy2+9;

   // draw a frame around checkbox rectangles
   al_draw_rectangle(bf2x1, bfy1, bf2x2, bfy2, mColor.pc[c], 1);

   // draw connecting lines
   al_draw_line(bf2x3, bfy2, bf2x3, bf2y4, mColor.pc[c], 1);
   al_draw_line(bf2x3, bf2y4, bfxt-2, bf2y4, mColor.pc[c], 1);

   // draw a frame for text and buttons
   al_draw_rectangle(bfxt-2, bf2y4-6, bfxb+127, bf2y4+6, mColor.pc[c], 1);

   // draw text and buttons
   al_draw_text(mFont.pr8, mColor.pc[c], bfxt, bf2y4-4, 0, "print to console");
   ya = bf2y4-5;

   if (mWidget.mButton(0, bfxb, bfxb+56,   1, ya, 10,    1, 2, 0, 1,   c+bco, 0, 15, 0, 0, "All On",   0))
      for (int i=0; i<100; i++) if (mLog.log_types[i].group == log_group) mLog.log_types[i].action |= LOG_ACTION_PRINT;
   if (mWidget.mButton(0, bfxb+62, bfxb+126,   1, ya, 10,    1, 2, 0, 1,   c+bco, 0, 15, 0, 0, "All Off",   0))
      for (int i=0; i<100; i++) if (mLog.log_types[i].group == log_group) mLog.log_types[i].action &= ~LOG_ACTION_PRINT;


   // save log options
   ya+=34;
   xa = cfp_x1 + 36;
   xb = cfp_x2 - 10;

   mWidget.mCheckBox(0, xa, xb, ya, 10, 0, mLog.autosave_log_on_level_done,    "save log on level done",   7, fc, 0);
   mWidget.mCheckBox(0, xa, xb, ya, 10, 0, mLog.autosave_log_on_level_quit,    "save log on level quit",   7, fc, 0);
   mWidget.mCheckBox(0, xa, xb, ya, 10, 0, mLog.autosave_log_on_program_exit,  "save log on program exit", 7, fc, 0);


   // last section
   xa = cfp_x1 + 10; // restore xa
   ya = 352;         // static y pos
   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   if (log_group == 2)
   {
      if (mWidget.mButton(0, xa+40, xb-40,   ya, 16,    1, 2, 0, 1,   13, 0, 15, 0, 0, "Open Most Recent Profile Graph",   0)) mLog.run_profile_graph(0);
      ya += 4;
      if (mWidget.mButton(0, xa+40, xb-40,   ya, 16,    1, 2, 0, 1,   10, 0, 15, 0, 0, "Select and Open Profile Graph",    0)) mLog.run_profile_graph(1);
   }
   else
   {
      if (mWidget.mButton(0, xa+20, xb-20,   ya, 16,    1, 2, 0, 1,   13, 0, 15, 0, 0, "Open Most Recent Log In Log File Viewer",   0)) mLog.log_file_viewer(2);
      ya += 4;
      if (mWidget.mButton(0, xa+20, xb-20,   ya, 16,    1, 2, 0, 1,   10, 0, 15, 0, 0, "Select And Open Log In Log File Viewer",    0)) mLog.log_file_viewer(1);
   }

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   if (mWidget.mButton(5, cfp_txc, 20,   ya, 16,    1, 2, 0, 1,   12, 0, 15, 0, 0, "Start Single Player Game",    0))
   {
      mLoop.state[0] = PM_PROGRAM_STATE_SINGLE_PLAYER_NEW_GAME;
      mLoop.quit_action = 3; // settings
      al_hide_mouse_cursor(mDisplay.display);
      mConfig.save_config();
      return 1;
   }

   ya +=  line_spacing;//+=  mLoop.pct_y8;
   xb = xa+180;

   if (mWidget.mButton(0, xa+20, xb,   1, ya, 14,    1, 2, 0, 1,   9, 0, 15, 0, 0, "Host Network Game",    0))
   {
      mLoop.state[0] = PM_PROGRAM_STATE_SERVER_NEW_GAME;
      mLoop.quit_action = 3; // settings
      al_hide_mouse_cursor(mDisplay.display);
      mConfig.save_config();
      return 1;
   }
   xa = xa+200;
   xb = cfp_x2 - 30;
   if (mWidget.mButton(0, xa, xb,   ya, 16,    1, 2, 0, 1,   8, 0, 15, 0, 0, "Join Network Game",    0))
   {
      mLoop.state[0] = PM_PROGRAM_STATE_CLIENT_NEW_GAME;
      mLoop.quit_action = 3; // settings
      al_hide_mouse_cursor(mDisplay.display);
      mConfig.save_config();
      return 1;
   }
   return 0;
}





// ---------------------------------------------------------------
//  18 - misc
// ---------------------------------------------------------------
void mwSettings::page_misc()
{
   int line_spacing = 12;
   //line_spacing +=  mLoop.pct_y;
   int xa = cfp_x1 + 10;
   int xb = cfp_x2 - 10;
   int ya = cfp_y1 + 10;
   int bts = 16;
   int tc = 13;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   if (mWidget.mButton(0, xa,     xa+120,   1, ya, bts-2,    1, 2, 0, 1,   12, 0, 15, 0, 0, "Spline adjust",   0)) mLogo.spline_adjust();
   if (mWidget.mButton(0, xa+130, xa+250,   1, ya, bts-2,    1, 2, 0, 1,   12, 0, 15, 0, 0, "Spline reset",    0)) mLogo.initialize();
   if (mWidget.mButton(0, xa+260, xa+370,   1, ya, bts-2,    1, 2, 0, 1,    8, 0, 15, 0, 0, "Spline test",     0)) mLogo.spline_test();
   ya += bts;

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);

   if (mWidget.mButton(5, cfp_txc,  0,   ya, bts,    1, 2, 0, 1,   12, 0, 15, 0, 0, "Recreate Level Icons",       0)) mLevelIcons.create_regular_level_icons();
   ya += bts/2;
   if (mWidget.mButton(5, cfp_txc,  0,   ya, bts,    1, 2, 0, 1,   12, 0, 15, 0, 0, "Recreate Web Level Icons",   0)) mLevelIcons.create_webpage_level_icons();

   ya = cfp_draw_line(xa-6, xb+6, ya, line_spacing, tc);



   /*
   int old_mln = mVisualLevel.max_level_num;
   mWidget.slideri(xa, ya, xb, bts,  0,0,0,0,  0,8,15,15, 0,0,1,0, mVisualLevel.max_level_num, 100, 4, 1, "Max Level Number for Visual Level Select:");
   if (old_mln != mVisualLevel.max_level_num) mVisualLevel.load_visual_level_select_done = 0;
   ya -=2;

*/

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);

   ya +=4;



   mWidget.mCheckBox(0, xa, xb, ya, bts, 0, mDemoMode.demo_debug_complete_level_on_gate_with_fire,     "Pressing fire on gate marks level complete", 15, 15, 0);
   mWidget.mCheckBox(0, xa, xb, ya, bts, 0, mDemoMode.demo_debug_running_demo_saves_level_data,        "Running demo always saves level data", 15, 15, 0);

   ya = cfp_draw_line(cfp_x1+4, cfp_x2-4, ya, line_spacing, tc);

//   ya+=bts+4;
   mWidget.mCheckBox(1, xa, xb, 1, ya, bts, 0, mLevel.make_backup_on_save_level, "Make backup when saving level", 15, 15, 0);
   ya+=bts+4;
   mWidget.mCheckBox(1, xa, xb, 1, ya, bts, 0, mBitmapTools.make_backup_on_save_bitmap, "Make backup when saving bitmap", 15, 15, 0);
   ya+=bts+4;
   mWidget.mCheckBox(1, xa, xb, 1, ya, bts, 0, mEditorMain.level_editor_quit_confirmation_dialog, "Level editor quit confirmation dialog", 15, 15, 0);








}








