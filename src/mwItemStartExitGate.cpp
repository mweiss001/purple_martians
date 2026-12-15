// mw_ItemStartExitGate.cpp

#include "pm.h"
#include "mwLevel.h"
#include "mwItem.h"
#include "mwBitmap.h"
#include "mwColor.h"
#include "mwLoop.h"
#include "mwGameEvent.h"
#include "mwFont.h"
#include "mwMain.h"
#include "mwConfig.h"
#include "mwDemoMode.h"
#include "mwScreen.h"
#include "mwGameState.h"
#include "mwInput.h"
#include "mwLevelIcons.h"
#include "mwNetgame.h"
#include "mwTriggerEvent.h"

/*

---------------------------------------------------------------
-- item[][0] 5 - PM_ITEM_TYPE_START
---------------------------------------------------------------
item[][1] = tiles
item[][6] mode
item[][7] start index
item[][8] no backsies
item[][9] trigger
*/


void mwItem::proc_start(int i)
{
   int et = item[i][9];                  // number of pm_event trigger we are looking for
   int trig = mTriggerEvent.event[et];   // is the trigger event set?
   if (et == 0) trig = 0;                // if event is zero, ignore
   if (trig) proc_start_collision(0, i); // force player 0
}


int mwItem::draw_start(int i, int x, int y, int shape)
{
   // is this start the spawn point for the active local player?
   if (item[i][7] == m_parent.mPlayer.syn[m_parent.mPlayer.active_local_player].spawn_point_index) shape = mBitmap.zz[0][21]; // show spinning
   else                                                                                            shape = mBitmap.zz[0][11]; // show static
   al_draw_bitmap(mBitmap.sprite[shape], x, y, 0);
   if (mLoop.level_editor_running) al_draw_textf(mFont.pixl, mColor.pc[12], x+10, y-4, ALLEGRO_ALIGN_CENTER, "%d", item[i][7]); // in lev editor, show start seq number
   return 1;
}


void mwItem::proc_start_collision(int p, int i)
{
   int cpi = m_parent.mPlayer.syn[p].spawn_point_index;  // current index for player
   int npi = item[i][7];                        // new spawn point index

   // count number of starts and put in array indexed by start index
   int ns = 0;
   int s[8] = {0};
   for (int i=0; i<500; i++)
      if (item[i][0] == 5)
      {
         ns++;
         s[item[i][7]] = i; // save index of this start
      }
   if (ns > 1)
   {
      // get these from start with index 0
      int mode = item[s[0]][6];
      int iio  = item[s[0]][8]; // increase index only

      if ((!iio) || ((iio) && (npi > cpi))) // if not iio, or iio and higher index
      {
         if (mode == 2) // check point common
         {
            for (p=0; p<8; p++)
               m_parent.mPlayer.syn[p].spawn_point_index = item[i][7]; // set new spawn point for all players
         }
         if (mode == 3) // check point individual
         {
            m_parent.mPlayer.syn[p].spawn_point_index = item[i][7]; // set new spawn point for this player
         }
      }
   }
}


int mwItem::find_gate_for_level(int level)
{
   for (int i=0; i<500; i++)
      if ((item[i][0] == 18) && (item[i][6] == level)) return i;
   return -1;
}


int mwItem::find_gate_for_player(int p)
{
   return find_gate_for_level(m_parent.mPlayer.syn[p].overworld_last_touched_gate_level);
}

void mwItem::set_player_start_pos(int p)
{
   //printf("set player:%d start pos\n", p);

   int item_to_get_start_from = -1;

   // in overworld level, player starts at the last gate they touched
   if (m_parent.last_level_loaded == 1)
   {
      item_to_get_start_from = find_gate_for_player(p);
      if (item_to_get_start_from == -1)
      {
         //printf("Player:%d entering overworld, but failed to find gate for level:%d\n", p, m_parent.mPlayer.syn[p].overworld_last_touched_gate_level);
      }
      //else printf("Player:%d entering overworld, found gate for level:%d\n", p, m_parent.mPlayer.syn[p].overworld_last_touched_gate_level);

//      if (p == 0) printf("Player:%d entering overworld, found gate:%d for level:%d  x:%d y:%d x:%.0f y:%.0f\n", p, item_to_get_start_from, m_parent.mPlayer.syn[p].overworld_last_touched_gate_level, item[item_to_get_start_from][4], item[item_to_get_start_from][5], itemf[item_to_get_start_from][0], itemf[item_to_get_start_from][1] );


   }


   if (item_to_get_start_from == -1) // start item not found yet....
   {
      // count the starts and put them in an array
      int ns = 0;
      int s[8] = {0};
      for (int i=0; i<500; i++)
         if (item[i][0] == 5)
         {
            ns++;
            s[item[i][7]] = i; // save index of this start
         }
      if (ns == 0) printf("Lev:%d - Error setting player position: No start item found\n", mLevel.play_level);
      else
      {
         // syn[p].spawn_point_index is saved for every player
         // it is the current index into the array of starts

         // if only one start, that has to be the one we use
         if (ns == 1) m_parent.mPlayer.syn[p].spawn_point_index = 0;

         // if more than one start....
         if (ns > 1)
         {
            int mode = item[s[0]][6];
            if (mode == 0)
            {
               printf("Lev:%d - Error setting player position: In start mode:0 there should be only one start.. all other starts are ignored.\n", m_parent.last_level_loaded);
               m_parent.mPlayer.syn[p].spawn_point_index = 0;
            }
            if (mode == 1) // team start
            {
               if (p % 2) m_parent.mPlayer.syn[p].spawn_point_index = 1; // odd
               else       m_parent.mPlayer.syn[p].spawn_point_index = 0; // even
            }
            if ((mode == 2) || (mode == 3)) // check point common and individual
            {
               //if (!cont) syn[p].spawn_point_index = 0; // initial
            }
         }
         // translate spawn_point index into an item we can get a position from
         item_to_get_start_from = s[m_parent.mPlayer.syn[p].spawn_point_index];
      }
   }
   // if after all that we do not have an item, pick a default place to start the player
   if (item_to_get_start_from == -1)
   {
      m_parent.mPlayer.syn[p].x = 100;
      m_parent.mPlayer.syn[p].y = 100;
   }
   // set the player's position from the item position
   else
   {
      m_parent.mPlayer.syn[p].x = itemf[item_to_get_start_from][0];
      m_parent.mPlayer.syn[p].y = itemf[item_to_get_start_from][1];
      //printf("Player:%d setting position x:%0.f y:%0.f\n", p, m_parent.mPlayer.syn[p].x, m_parent.mPlayer.syn[p].y );
   }
}






/*
---------------------------------------------------------------
- item[][0] 3 - PM_ITEM_TYPE_EXIT
---------------------------------------------------------------
item[][8] exit with x enemies left

*/

int mwItem::draw_exit(int i, int x, int y, int shape)
{
   al_draw_bitmap(mBitmap.sprite[399], x, y, 0); // 'exit' text not shown
   if (mLoop.frame_num % 60 > 30)
      al_draw_text(mFont.pixl, mColor.pc[10], x+11, y-2, ALLEGRO_ALIGN_CENTER, "EXIT");

   int exit_enemys_left = m_parent.mEnemy.num_enemy - item[i][8];
   if (exit_enemys_left > 0) // locked
   {
      al_draw_bitmap(mBitmap.sprite[366], x, y, 0); // show lock
      if (mLoop.frame_num % 60 < 30)
         al_draw_textf(mFont.pixl, mColor.pc[14], x+11, y-2, ALLEGRO_ALIGN_CENTER, "%d", exit_enemys_left);
   }
   return 1;
}

void mwItem::proc_exit_collision(int p, int i)
{
   //printf("proc_exit_collision(p:%d, i:%d)\n", p, i);

   int exit_enemys_left = m_parent.mEnemy.num_enemy - item[i][8];
   if (exit_enemys_left <= 0)
   {
      if ((mGameState.level_done_mode == 0) && (!mNetgame.ima_client)) // only trigger from mode 0 and client can never locally exit
      {
         mGameState.level_done_mode = 12;
         mGameState.level_done_timer = 0;
         mGameState.level_done_x = itemf[i][0];
         mGameState.level_done_y = itemf[i][1];
         mGameState.level_done_player = p;
         mGameState.level_done_frame = mLoop.frame_num;

         if (!mMain.classic_mode) mGameState.level_done_next_level = 1;                             // in story mode all exits return to overworld
         else mGameState.level_done_next_level = m_parent.get_next_level(m_parent.play_level, 199, 1);  // otherwise do next chron level
         mGameEvent.add(PM_GAME_EVENT_UNLOCKED_EXIT, 0, 0, p, 0, 0, 0);
      }
   }
   else mGameEvent.add(PM_GAME_EVENT_LOCKED_EXIT, 0, 0, p, i, exit_enemys_left, 0); // not enough dead yet
}







/*

---------------------------------------------------------------
-- 18 - PM_ITEM_TYPE_GATE
---------------------------------------------------------------
item[][1] = draw mode
0 Draw Mode:Legacy
1 Draw Mode:Gold Colored Door
2 Draw Mode:Wooden Door
3 Draw Mode:Metal Door
4 Draw Mode:Portcullis

item[][6]  = level
item[][7]  = current display page
item[][10] = level icon size
item[][11] = hover level icon size

*/


void mwItem::proc_gate_collision(int p, int i)
{
   m_parent.mPlayer.syn[p].hovered_gate = i;

   int lev = item[i][6];

   if (m_parent.mPlayer.syn[p].overworld_last_touched_gate_level != lev)
   {
      m_parent.mPlayer.syn[p].overworld_last_touched_gate_level = lev;
      if (p == 0) mConfig.save_config(PM_CFG_SAVE_OVERWORLD_GATE_LAST_TOUCHED); // clients do not save to config
   }

   if ((mDemoMode.debug_complete_level_by_pressing_fire_on_gate) && (m_parent.mPlayer.syn[p].fire))
   {
      if (mInput.SHFT())
      {
         printf("debug set level coin complete \n");
         mLevel.add_play_data_record(lev, 3);
      }
      else if (mInput.CTRL())
      {
         printf("debug set level perfect \n");
         mLevel.add_play_data_record(lev, 4);
      }
      else
      {
         printf("debug set level complete \n");
         mLevel.add_play_data_record(lev, 2);
      }
      mLevel.load_level_by_number(1, 0, 0);
   }


   // if local player is hovering gate, load l2
   if (p == mLevel.mPlayer.active_local_player) l2.load_level_l2(lev);

   // -------------------------------------------------------
   // enter
   // -------------------------------------------------------

   // if not already in level_done_mode
   // and not client (client can never locally enter gate)
   // and UP pressed:
   // start level_done_mode

   if (!mGameState.level_done_mode && !mNetgame.ima_client && m_parent.mPlayer.syn[p].up)
   {
      mGameState.level_done_mode = 29;
      mGameState.gate_enter_item = i;
      // force page 0 (level icon) for transition
      item[i][7] = 0;
   }


   // if DOWN pressed, cycle display pages
   if (m_parent.mPlayer.if_players_ctrl_just_pressed(p, PM_COMPMOVE_DOWN)) item[i][7]++;


   // enforce page limits
   int status = mLevel.data[lev].status;

   if ((status == 0) && (item[i][7] > 1)) item[i][7] = 0;
   if ((status == 1) && (item[i][7] > 2)) item[i][7] = 0;
   if ((status > 1)  && (item[i][7] > 4)) item[i][7] = 0;

   // no demo page in netgame
   //if (((mNetgame.ima_server) || (mNetgame.ima_client)) && (item[i][7] == 4)) item[i][7] = 0;
   if (mNetgame.active() && item[i][7] == 4) item[i][7] = 0;

}



void mwItem::draw_level_icon(int i)
{
   // get icon size
   float size = item[i][10];

   // get position (centered on and relative to gate icon
   float lx1 = item[i][4] - size/2  + 10;
   float ly1 = item[i][5] - size    + 19;
   float lx2 = lx1 + size;
   float ly2 = ly1 + size;



   int level = item[i][6];
   int status = mLevel.data[level].status;
   int color = mLevel.level_status_color[status];


   // clear background
   al_draw_filled_rectangle(   lx1,   ly1,   lx2, ly2, mColor.pc[0]);

   // draw level icon
   mLevelIcons.draw_level_icon(level, lx1, ly1, size);

   // draw frame
   al_draw_rectangle(          lx1,   ly1-0.5,   lx2+1, ly2+0.5, mColor.pc[color], 1);


   // draw and frame the level name
   int xc = item[i][4] + 10; // x center of gate tile
   char name[80];
   strcpy(name, mLevel.data[level].level_name);
   if (mLevel.level_stats_show_level_number) sprintf(name, "%d %s", level, mLevel.data[level].level_name);
   mScreen.draw_framed_text(xc, ly1-9, 0, mFont.pixl, color, 15, name);
}



void mwItem::get_gate_tile_index_and_seq(int i, int &gate_tile_index, int &seq)
{
   gate_tile_index = 0;
   int draw_mode = item[i][1];
   if (draw_mode == 1) // gold door with inset color highlight based on status
   {
      int lev = item[i][6];
      gate_tile_index = mLevel.data[lev].status-1;
      if (gate_tile_index < 0) gate_tile_index = 0;
   }

   if (draw_mode == 2) gate_tile_index = 4; // wooden door
   if (draw_mode == 3) gate_tile_index = 5; // grey metal door
   if (draw_mode == 4) gate_tile_index = 6; // portcullis

   // set the gate tile sequence
   seq = 0; // closed door

   // only if level_done_mode is active and this door is gate_enter_item
   if ((mGameState.level_done_mode) && (mGameState.gate_enter_item == i))
   {
      if (mGameState.level_done_mode)      seq = 2; // fully open door
      if (mGameState.level_done_mode > 27) seq = 1; // partially open door
   }
}


void mwItem::draw_gate_tile(int i, int size)
{
   int gate_tile_index = 0;
   int seq = 0;
   get_gate_tile_index_and_seq(i, gate_tile_index, seq);

   int x = item[i][4];
   int y = item[i][5]-1;

   if (size == 1) al_draw_scaled_bitmap(mBitmap.gate_tile[gate_tile_index][seq], 0, 0, 40, 60,  x-10,  y-39,  40, 60,  0); // full size
   if (size == 2) al_draw_scaled_bitmap(mBitmap.gate_tile[gate_tile_index][seq], 0, 0, 40, 60,  x,     y-9,   20, 30,  0); // half size
   if (size == 3) al_draw_scaled_bitmap(mBitmap.gate_tile[gate_tile_index][seq], 0, 0, 40, 60,  x-5,   y-24,  30, 45,  0); // 3/4 size



   // draw lock overlay
   int xc = x+10; // center of tile
   int yc = y-5;  // center of tile
   int lev = item[i][6];
   int status = mLevel.data[lev].status;
   if (status == 0) al_draw_scaled_bitmap(mBitmap.tile[153], 7, 6, 6, 8, xc-3, yc+7, 6, 8, 0);
}



int mwItem::draw_gate(int i, int x, int y, int custom)
{
   // to fix default shape from selection window PDE
   if (item[i][1] == 940) item[i][1] = 0;

   if (custom) al_draw_bitmap(mBitmap.sprite[139], x, y, 0 );
   else
   {
      bool player_on_gate = false;
      for (int p=0; p<NUM_PLAYERS; p++)
         if ((m_parent.mPlayer.syn[p].active) && (m_parent.mPlayer.syn[p].hovered_gate == i)) player_on_gate = true;

      // draw level icon with frame and title
      if (!player_on_gate)
      {
         draw_level_icon(i);
         int gate_size = 3;
         if (item[i][10]<100) gate_size = 2;
         draw_gate_tile(i, gate_size);
      }
   }
   return 1;
}



void mwItem::draw_gate_hover_info(int i, int page)
{
   int x = item[i][4];
   int y = item[i][5];
   int xc = x + 10; // center of tile

   if (page == -1) page = item[i][7];

   int bs = 200; //  + mLoop.pct_y; // page size

   // if level icon page, get page size from hover level icon size
   if (page == 0) bs = item[i][11];

   int by = y+20; // y start pos

   int level = item[i][6];
   int status = mLevel.data[level].status;
   int color = mLevel.level_status_color[status];

   if (status == 0) // locked
   {
      mScreen.draw_framed_text(xc, y+21, 0, mFont.pixl, color, 15, " DOWN - Cycle Info ");
      if (page == 0) show_page(i, 0, xc, bs, by); // level icon map
      if (page == 1) show_page(i, 7, xc, bs, by); // not completed general
   }
   if (status == 1) // ready (not completed)
   {
      mScreen.draw_framed_text(xc, y+21, 0, mFont.pixl, color, 15, " UP - Start Level ");
      mScreen.draw_framed_text(xc, y+31, 0, mFont.pixl, color, 15, " DOWN - Cycle Info ");
      if (page == 0) show_page(i,  0, xc, bs, by); // level icon map
      if (page == 1) show_page(i,  7, xc, bs, by); // not completed general
      if (page == 2) show_page(i, 12, xc, bs, by); // demo
   }
   if (status > 1) // completed
   {
      mScreen.draw_framed_text(xc, y+21, 0, mFont.pixl, color, 15, " UP - Start Level ");
      mScreen.draw_framed_text(xc, y+31, 0, mFont.pixl, color, 15, " DOWN - Cycle Info ");
      if (page == 0) show_page(i,  0, xc, bs, by); // level icon map
      if (page == 1) show_page(i,  1, xc, bs, by); // general
      if (page == 2) show_page(i,  2, xc, bs, by); // times
      if (page == 3) show_page(i,  3, xc, bs, by); // purple coins
      if (page == 4) show_page(i, 12, xc, bs, by); // demo
   }

   // draw the gate tile on top
   if (page != 0) draw_gate_tile(i, 1);

}


void mwItem::draw_level_icon_direct_to_screen(int i)
{
   // only draw for page 0
   if (item[i][7] != 0) return;

   // level icon origin
   float size = item[i][11];
   float lix1 = item[i][4]-size/2 + 10;
   float liy1 = item[i][5]-size   + 19;

   // find actual screen position
   float ex1=0, ey1=0;
   m_parent.calc_actual_screen_position(lix1, liy1, ex1, ey1);
   float ex2=0, ey2=0;
   m_parent.calc_actual_screen_position(lix1+size, liy1+size, ex2, ey2);

   // get new scaled size
   float esize = ex2 - ex1;

   // test draw
   //al_draw_rectangle(ex1, ey1, ex2, ey2, mColor.Red, 1);

   int level = item[i][6];

   // draw from loaded l2 - this should always draw
   if (l2.valid_level_loaded && l2.last_level_loaded == level)
   {
      l2.draw_level3(NULL, level, ex1, ey1, esize, 1, 1, 1, 1, 0, 0 );
   }
   // if l2 does not have the level we want, try mLevel
   else if (mLevel.valid_level_loaded && mLevel.last_level_loaded == level)
   {
      mLevel.draw_level2(NULL, ex1, ey1, esize, 1, 1, 1, 1, 0, 0 );
   }
   // last resort, draw from stored level icons (low res)
   else
   {
      mLevelIcons.draw_level_icon(level, ex1, ey1, esize);
   }

   // draw gate icon on top
   float gx1 = item[i][4] - 10;
   float gy1 = item[i][5] - 40;
   float gx2 = gx1 + 40;
   float gy2 = gy1 + 60;

   // find actual screen position2
   float gex1=0, gey1=0;
   m_parent.calc_actual_screen_position(gx1, gy1, gex1, gey1);
   float gex2=0, gey2=0;
   m_parent.calc_actual_screen_position(gx2, gy2, gex2, gey2);
   float gew = gex2 - gex1;
   float geh = gey2 - gey1;

   int gate_tile_index = 0;
   int seq = 0;
   get_gate_tile_index_and_seq(i, gate_tile_index, seq);

   al_draw_scaled_bitmap(mBitmap.gate_tile[gate_tile_index][seq], 0, 0, 40, 60, gex1, gey1, gew, geh, 0);
}



void mwItem::show_page(int i, int page, int xc, int bs, int by)
{
   if (page) by -=40;

   float o = 0.5;

   int pad_page = 0; // mLoop.pct_y;

   // page x1 and x2 from xc and level icon width
   float x1 = (float)(xc-bs/2 - 1) + o;
   float x2 = (float)(xc+bs/2 + 1) - o;

   float size = 0;

   // debug initial y pos
   //al_draw_line(x1-100, ya, x2+100, ya, mColor.Red, 1);

   // debug center
   // al_draw_line(xc, ya-100, xc, ya+bs+100, mColor.Red, 1);

   int level = item[i][6];
   int status = m_parent.data[level].status;
   int color = m_parent.level_status_color[status];

   if (page == 0) // level icon map
   {
      size = bs+1;
      float ya = by - size + o;

      // clear
      al_draw_filled_rectangle(x1-pad_page, ya-pad_page, x2+pad_page, by, mColor.pc[0]);

      // draw -- this is now drawn direct to screen
      //mLevelIcons.draw_level_icon(x1+1, ya+1, bs, level);

      // frame
      al_draw_rectangle(x1, ya-1, x2, by-0.5, mColor.pc[color], 1);
   }

   char msg[80];
   int yi=10;

   if (page == 1) // general
   {
      size = (6*yi)+15;
      float ya = by - size + o;
      al_draw_filled_rectangle(x1, ya, x2, by, mColor.pc[0]);
      al_draw_rectangle(x1, ya, x2, by, mColor.pc[color], 1);
      draw_line(x1+2, x2-1, ya+3, "Status", m_parent.level_status_text[m_parent.data[level].status], m_parent.level_status_color[m_parent.data[level].status]);
      al_draw_line(x1, ya+12, x2, ya+12, mColor.pc[color], 1);
      ya+=14.5;
      draw_line(x1+2, x2-1, ya, "Min Time Overall",   chrms(m_parent.data[level].time_best,           msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Min Time w/coins",   chrms(m_parent.data[level].time_best_all_coins, msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Min Player Deaths",  chrd(m_parent.data[level].min_respawns,         msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Max Purple Coins",   chrd(m_parent.data[level].max_coins_collected,  m_parent.data[level].tot_coins, msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Max Enemies Killed", chrd(m_parent.data[level].max_enemies_killed,   msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Min Enemies Left",   chrd(m_parent.data[level].min_enemies_left,     msg), 15); ya+=yi;
   }

   if (page == 7) // not completed general
   {
      size = (3*yi)+15;
      float ya = by - size + o;
      al_draw_filled_rectangle(x1, ya, x2, by, mColor.pc[0]);
      al_draw_rectangle(x1, ya, x2, by, mColor.pc[color], 1);
      draw_line(x1+2, x2-1, ya+3, "Status", m_parent.level_status_text[m_parent.data[level].status], m_parent.level_status_color[m_parent.data[level].status]);
      al_draw_line(x1, ya+12, x2, ya+12, mColor.pc[color], 1);
      ya+=14.5;
      draw_line(x1+2, x2-1, ya, "Par Time",     chrms(m_parent.data[level].time_par,      msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Purple Coins", chrd(m_parent.data[level].tot_coins,      msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Times Played", chrd(m_parent.data[level].times_played,   msg), 15); ya+=yi;
   }



   if (page == 2) // times
   {
      size = (9*yi)+25;
      float ya = by - size + o;
      al_draw_filled_rectangle(x1, ya, x2, by, mColor.pc[0]);
      al_draw_rectangle(x1, ya, x2, by, mColor.pc[color], 1);
      al_draw_bitmap(mBitmap.sprite[531], x1+2, ya+1, 0); // show timer icon
      al_draw_text(mFont.pr8, mColor.pc[15], xc, ya+8, ALLEGRO_ALIGN_CENTER | ALLEGRO_ALIGN_INTEGER, "Time to Complete");
      al_draw_line(x1, ya+22, x2, ya+22, mColor.pc[color], 1);
      ya+=24.5;

      draw_line(x1+2, x2-1, ya, "Par Time",          chrms(m_parent.data[level].time_par,            msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Min Time Overall",  chrms(m_parent.data[level].time_best,           msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Min Time w/coins",  chrms(m_parent.data[level].time_best_all_coins, msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Max Time",          chrms(m_parent.data[level].time_worst,          msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Avg Time",          chrms(m_parent.data[level].time_average,        msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Total Play Time",   chrms(m_parent.data[level].time_total,          msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Times Played",      chrd(m_parent.data[level].times_played,         msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Times Completed",   chrd(m_parent.data[level].times_beat,           msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Times Quit",        chrd(m_parent.data[level].times_quit,           msg), 15); ya+=yi;
   }

   if (page == 3) // purple coins
   {
      size = (2*yi)+25;
      float ya = by - size + o;
      al_draw_filled_rectangle(x1, ya, x2, by, mColor.pc[0]);
      al_draw_rectangle(x1, ya, x2, by, mColor.pc[color], 1);
      al_draw_bitmap(mBitmap.sprite[197], x1+2, ya+1, 0); // show purple coin
      al_draw_text(mFont.pr8, mColor.pc[15], xc, ya+8, ALLEGRO_ALIGN_CENTER | ALLEGRO_ALIGN_INTEGER, "Purple Coins");
      al_draw_line(x1, ya+22, x2, ya+22, mColor.pc[color], 1);
      ya+=24.5;

      draw_line(x1+2, x2-1, ya, "Collected", chrd(m_parent.data[level].max_coins_collected, msg), 15); ya+=yi;
      draw_line(x1+2, x2-1, ya, "Total",     chrd(m_parent.data[level].tot_coins,           msg), 15); ya+=yi;
   }


   if (page == 12) // run demo for level
   {
      if ((m_parent.data[level].times_beat == 0) && (m_parent.data[level].times_played > 2)) // if not beat and started > 2 time
      {
         size = (4*yi)+14;
         float ya = by - size + o;

         al_draw_filled_rectangle(x1, ya, x2, by, mColor.pc[0]);
         al_draw_rectangle(x1, ya, x2, by, mColor.pc[color], 1);
         al_draw_text(mFont.pr8, mColor.pc[15], xc, ya+1, ALLEGRO_ALIGN_CENTER | ALLEGRO_ALIGN_INTEGER, "Run Demo");
         al_draw_line(x1, ya+11, x2, ya+11, mColor.pc[color], 1);
         ya+=13.5;

         al_draw_textf(mFont.pr8, mColor.pc[15], xc, ya, ALLEGRO_ALIGN_CENTER | ALLEGRO_ALIGN_INTEGER, "type 'demo' to run demo");  ya+=yi*2;
         al_draw_textf(mFont.pr8, mColor.pc[15], xc, ya, ALLEGRO_ALIGN_CENTER | ALLEGRO_ALIGN_INTEGER, "type 'cheat' to let demo"); ya+=yi;
         al_draw_textf(mFont.pr8, mColor.pc[15], xc, ya, ALLEGRO_ALIGN_CENTER | ALLEGRO_ALIGN_INTEGER, "complete level for you");   ya+=yi;

         if (m_parent.skc_trigger_demo)
         {
            m_parent.skc_trigger_demo = 0;
            mDemoMode.run_single_from_gate(level);
         }
      }
      else
      {
         size = (1*yi)+14;
         float ya = by - size + o;
         al_draw_filled_rectangle(x1, ya, x2, by, mColor.pc[0]);
         al_draw_rectangle(x1, ya, x2, by, mColor.pc[color], 1);
         al_draw_text(mFont.pr8, mColor.pc[15], xc, ya+1, ALLEGRO_ALIGN_CENTER | ALLEGRO_ALIGN_INTEGER, "Run Demo");
         al_draw_line(x1, ya+11, x2, ya+11, mColor.pc[color], 1);
         ya+=13.5;

         al_draw_textf(mFont.pr8, mColor.pc[15], xc, ya, ALLEGRO_ALIGN_CENTER | ALLEGRO_ALIGN_INTEGER, "type 'demo' to run demo"); ya+=yi;

         if (m_parent.skc_trigger_demo)
         {
            m_parent.skc_trigger_demo = 0;
            if (m_parent.skc_trigger_demo_cheat) m_parent.skc_trigger_demo_cheat = 0; // do nothing if trying to cheat here
            else mDemoMode.run_single_from_gate(level);
         }
      }
   }

   // draw the framed level name
   float ya = by - size - 12 + o;

   char name[80];
   strcpy(name, m_parent.data[level].level_name);
   if (m_parent.level_stats_show_level_number) sprintf(name, "%d %s", level, m_parent.data[level].level_name);
   mScreen.draw_framed_text(xc, ya, 0, mFont.pr8, color, 15, name);

   // // draw badges
   // int badge_y = ya+14; // + mLoop.pct_y; // up
   // if (!dir) badge_y = ya-10; // down
   //
   // // show icon for purple coin achievement
   // if (mLevel.data[lev].max_coins_collected == mLevel.data[lev].tot_coins)
   //    mBitmap.spin_shape(197, xc-56, badge_y, 0, 0, 20, 20, 1.0, 0.4, 30);
   //
   // // show icon for par time achievement
   // if ((mLevel.data[lev].time_best_all_coins > 0) && (mLevel.data[lev].time_best_all_coins < mLevel.data[lev].time_par))
   //    mBitmap.spin_shape(198, xc+56-20, badge_y, 0, 0, 20, 20, 1.0, 0.8, 40);
   //

}



// draws left justified txt1, right justified txt2, and '...' in between
void mwItem::draw_line(int x1, int x2, int y, const char * txt1, const char * txt2, int col)
{
   // make my own copy of txt1 to append "."
   char lt[200];
   strcpy(lt, txt1);

   int mtl = (x2-x1)/8; // max text length
   int tl = strlen(txt1);
   int bs = mtl-tl; // blank spaces to fill
   for (int i=0; i<bs; i++) strcat(lt, ".");

   al_draw_text(mFont.pr8, mColor.pc[15], x1+1, y, 0, lt);

   tl = strlen(txt2)*8;
   al_draw_filled_rectangle(x2-tl-4, y, x2, y+8, mColor.pc[0]);

   al_draw_text(mFont.pr8, mColor.pc[col], x2-tl-1, y, 0, txt2);
}


// format time from frames to seconds or minutes
char * mwItem::chrms(int time, char* ft)
{
   // less than 1 minute
   if (time < 2400) sprintf(ft, "%0.1fs", (float)time/40);

   // less than 1 hour
   else if (time < 144000)
   {
      int m = time / 2400;    // minutes
      int rt = time - m*2400; // remaining portion that is less than 1 minute
      sprintf(ft, "%d:%02d", m, rt/40);
   }
   else
   {
      int h = time / 144000;    // hours
      int rt = time - h*144000; // remaining portion that is less than 1 hour
      int m = rt / 2400;        // minutes
      rt -= m*2400;             // remaining portion that is less than 1 minute
      sprintf(ft, "%d:%02d:%02d", h, m, rt/40);
   }
   return ft;
}


char * mwItem::chrd(int v, char* ft)
{
   sprintf(ft, "%d", v);
   return ft;
}

char * mwItem::chrd(int v1, int v2, char* ft)
{
   sprintf(ft, "%d/%d", v1, v2);
   return ft;
}
