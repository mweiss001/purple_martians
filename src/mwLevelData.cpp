// mwLevelData.cpp

#include "pm.h"
#include "mwLevel.h"
#include "mwConfig.h"
#include "mwInput.h"
#include "mwMiscFnx.h"
#include "mwDemoMode.h"
#include "mwEditSelection.h"
#include "mwGmInfo.h"
#include "mwLevelIcons.h"
#include "mwLoop.h"
#include "mwMain.h"
#include "mwNetgame.h"
#include "mwSql.h"
#include "mwTriggerEvent.h"
#include "pm.h"
#include "pm.h"
#include "pm.h"
#include "pm.h"
#include "pm.h"




void mwLevel::add_play_data_record(int lev, int type)
{
   //printf("void mwLevel::add_play_data_record(lev:%d, type:%d))\n", lev, type);

   if (mNetgame.ima_client) return; // clients do not save locally
   if (lev == 1) return;            // never save for overworld

   int save_flag = 1;
   if (mPlayer.syn[mPlayer.active_local_player].control_method == PM_PLAYER_CONTROL_METHOD_DEMO_MODE) save_flag = 0; // if running demo mode, don't save data
   if (mLevel.skc_trigger_demo_cheat) save_flag = 1;                        // in cheat mode save data
   if (mDemoMode.demo_debug_running_demo_saves_level_data) save_flag = 1;   // or if this is option is set
   if (save_flag)
   {
      mLevel.skc_trigger_demo_cheat = 0;
      if (type > 1)  // debug - mark level complete with FIRE on gate
      {
         char sql[2000];

         int coins = 0;
         int time = data[lev].time_par;

         if (type == 2) // complete
         {
            time += 1200;
            coins = 0;
         }
         if (type == 3) // coin complete
         {
            time += 1200;
            coins = data[lev].tot_coins;
         }
         if (type == 4) // perfect
         {
            time = data[lev].time_par - 1;
            coins = data[lev].tot_coins;
         }
         sprintf(sql, "INSERT INTO play_data (level, time, completed, num_players, player_respawns, enemies_killed, enemies_left, coins_collected) VALUES(%d, %d, %d, %d, %d, %d, %d, %d);", lev, time,  1, 0, 0,0,0,coins);

         //printf("sql:%s \n", sql);
         mSql.execute_sql(sql, mSql.db_play_data);
      }
      else
      {
         mGmInfo.calc();
         mGmInfo.add();
      }

      mLevel.calc_level_stats(lev);
      check_achievements();
      save_data();
      level_stats_bmp_msg_type = 0;
   }
}

// iterates all play_data for level and sets these variables
void mwLevel::calc_level_stats(int lev)
{

   data[lev].times_played = 0;
   data[lev].times_beat = 0;
   data[lev].times_quit = 0;

   data[lev].time_worst = 0;
   data[lev].time_average = 0;
   data[lev].time_total = 0;

   int time_played_completed_only = 0;

   char sql[4000];
   sprintf(sql, "SELECT time, completed, player_respawns, enemies_killed, enemies_left, coins_collected FROM play_data WHERE level=%d", lev );
   std::vector<std::vector<int>> matrix = {};
   mSql.execute_sql_and_return_2d_vector_int(sql, mSql.db_play_data, matrix );

   // iterate
   for (auto m : matrix)
   {
      int time = m[0];
      int completed = m[1];
      int player_respawns = m[2];
      int enemies_killed = m[3];
      int enemies_left = m[4];
      int coins_collected = m[5];

      data[lev].times_played++;
      data[lev].time_total += time;

      if (time > data[lev].time_worst) data[lev].time_worst = time;


      if (completed)
      {
         data[lev].times_beat++;
         time_played_completed_only += time;

         if (data[lev].status < 2) // if locked or ready, then this is completed for the first time
         {
            data[lev].status = 2; // mark as complete and set initial values
            data[lev].time_best             = time;
            data[lev].min_respawns          = player_respawns;
            data[lev].max_enemies_killed    = enemies_killed;
            data[lev].max_coins_collected   = coins_collected;
            data[lev].min_enemies_left      = enemies_left;

            // if all coins collected, set initial all coins time record
            if (coins_collected >= data[lev].tot_coins)
            {
               data[lev].status = 3; // all coins
               data[lev].time_best_all_coins = time;
            }
         }
         else // check for new best values
         {
            if (time              < data[lev].time_best)              data[lev].time_best              = time;
            if (player_respawns   < data[lev].min_respawns)           data[lev].min_respawns           = player_respawns;
            if (enemies_killed    > data[lev].max_enemies_killed)     data[lev].max_enemies_killed     = enemies_killed;
            if (coins_collected   > data[lev].max_coins_collected)    data[lev].max_coins_collected    = coins_collected;
            if (enemies_left      < data[lev].min_enemies_left)       data[lev].min_enemies_left       = enemies_left;

            // if all coins collected, check for new best all coins time record
            if (coins_collected >= data[lev].tot_coins)
            {
               data[lev].status = 3; // all coins
               if ((data[lev].time_best_all_coins == 0) || (time < data[lev].time_best_all_coins)) // no previous record or better than previous record
                  data[lev].time_best_all_coins = time;
            }
         }
      }
      else // non-completed record
      {
         data[lev].times_quit++;
         // only these can be updated by an incomplete level
         if (enemies_killed  > data[lev].max_enemies_killed)   data[lev].max_enemies_killed  = enemies_killed;
         if (coins_collected > data[lev].max_coins_collected)  data[lev].max_coins_collected = coins_collected;
      }
   }

   if (data[lev].times_beat) data[lev].time_average = time_played_completed_only / data[lev].times_beat; // average time (only count completed records)
   if ((data[lev].time_best_all_coins > 0) && (data[lev].time_best_all_coins < data[lev].time_par)) data[lev].status = 4; // perfect
}



void mwLevel::make_level_name_web_includes()
{
   char level_name[50];

   // printf("make_level_names_php_include()\n");

   FILE *filepntr_PHP = fopen("web/sessions/levelNames.php","w");
   fprintf(filepntr_PHP, "<?php\n\n$levelName = [\n");

   FILE *filepntr_JS = fopen("web/sessions/levelNames.js","w");
   fprintf(filepntr_JS, "export const levelName = [\n");

   for (int level=0; level<150; level++)
   {
                                          strcpy(level_name, "no level name");
      if (strlen(data[level].level_name)) strcpy(level_name, data[level].level_name);

      fprintf(filepntr_PHP, "   \"%s\",\n", level_name);
      fprintf(filepntr_JS,  "   \"%s\",\n", level_name);

   }

   fprintf(filepntr_PHP, "];\n\n?>");
   fprintf(filepntr_JS, "]\n");

   fclose(filepntr_PHP);
   fclose(filepntr_JS);

}





float mwLevel::calc_area_percent_complete(int area)
{
   int total = 0;
   int complete = 0;
   for (int l=0; l<PM_MAX_LEVEL_NUM; l++)
      if (data[l].area == area)
      {
         total++;
         if (data[l].status > 1) complete++;
      }
   if (total == 0) return 0;
   return (float)complete / (float)total;
}

int mwLevel::count_area_levels_complete(int area)
{
   int complete = 0;
   for (int l=0; l<PM_MAX_LEVEL_NUM; l++)
      if (data[l].area == area && data[l].status > 1) complete++;
   return complete;
}


bool mwLevel::is_area_complete(int area)
{
   int total = 0;
   int complete = 0;
   for (int l=0; l<PM_MAX_LEVEL_NUM; l++)
      if (data[l].area == area)
      {
         total++;
         if (data[l].status > 1) complete++;
      }
   if (total > complete) return 0;
   return 1;
}


bool mwLevel::is_area_coin_complete(int area)
{
   int total_coins = 0;
   int coins = 0;
   for (int l=0; l<PM_MAX_LEVEL_NUM; l++)
      if (data[l].area == area)
      {
         total_coins += data[l].tot_coins;
         coins += data[l].max_coins_collected;
      }
   if (total_coins > coins) return 0;
   return 1;
}


int mwLevel::find_area_from_level(int lev)
{
   int area = 0;

   for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
      if (area_array[i][0] == lev) area = area_array[i][1];

   printf("%d find_area_from_level(%d)\n", area, lev);

   return area;
}




void mwLevel::check_achievements()
{
   // check for completed areas

   // printf("check_achievements()\n");



   // area 1
   if (count_area_levels_complete(1) >= 1) // 2
   {
      overworld_area_array[2].visible = 1; // make next area visible
   }

   // area 2
   if (count_area_levels_complete(2) >= 1) // 4
   {
      overworld_area_array[3].visible = 1; // make next area visible
   }

   // area 3
   if (count_area_levels_complete(3) >= 1) // 6
   {
      overworld_area_array[4].visible = 1; // make next area visible
   }

   // area 4
   if (count_area_levels_complete(4) >= 1) // 8
   {
      overworld_area_array[5].visible = 1; // make next area 5 (dungeon) visible
      overworld_area_array[6].visible = 1; // make next area 6 (escape) also visible (but it still should be locked)
   }

   // area 5 (dungeon)
   if (count_area_levels_complete(5) >= 1) // 10
   {
      overworld_area_array[6].locked = 0; // unlock final area (escape)
   }

   // area 6 (escape)
   if (count_area_levels_complete(6))
   {
      overworld_area_array[7].visible = 1; // make next area visible
      overworld_area_array[8].visible = 1; // make next area visible
   }
}



/*
creates a message with internal scroll trigger
scroll x,y

msg x,y,w,h
msg frame color
msg flags
message text
*/

void mwLevel::create_msg_helper(int sx, int sy, int mx, int my, int mw, int mh, int mcol, int mflags, const char *msg )
{
   // create message
   int i = mItem.get_empty_item(10);
   mItem.item[i][2] = PM_ITEM_FLAG_STATIONARY;
   mItem.item[i][3] = mflags;
   mItem.item[i][4] = sx;
   mItem.item[i][5] = sy;
   mItem.item[i][6] = mx;
   mItem.item[i][7] = my;
   mItem.item[i][8] = mw;
   mItem.item[i][9] = mh;
   mItem.item[i][12] = 2; // display time
   mMiscFnx.set_int_3216(mItem.item[i][13], 15, mcol); // set text and frame colors
   mItem.mMessageText.set_text(i, msg);
}



/*
creates a message and trigger item set
trigger x,y,w,h
tcol - trigger color (0 is no draw)
msg x,y,w,h
msg frame color
msg flags
message text
*/


void mwLevel::create_msg_helper_trigger(int tx, int ty, int tw, int th, int tcol, int mx, int my, int mw, int mh, int mcol, int mflags, const char *msg )
{
   // get an unused event
   int ev = mTriggerEvent.get_unused_pm_event();

   // create trigger
   int i = mItem.get_empty_item(9);
   mItem.item[i][2] = PM_ITEM_FLAG_STATIONARY;
   mItem.item[i][3] |= PM_ITEM_TRIGGER_PLAYER;

   if (tcol)
   {
      mItem.item[i][3] |= PM_ITEM_TRIGGER_DRAW_ON;
      mItem.item[i][3] &= ~PM_ITEM_TRIGGER_COLOR; // clear
      mItem.item[i][3] |= (tcol << 17); // set

   }

   mItem.item[i][4] = tx-20;
   mItem.item[i][5] = ty+40;
   mItem.item[i][6] = tx;
   mItem.item[i][7] = ty;
   mItem.item[i][8] = tw;
   mItem.item[i][9] = th;
   mItem.item[i][11] = ev; // constant send when triggered

   // create message
   i = mItem.get_empty_item(10);
   mItem.item[i][1] = ev;
   mItem.item[i][2] = PM_ITEM_FLAG_STATIONARY;
   mItem.item[i][3] = mflags;
   mItem.item[i][4] = mx-20;
   mItem.item[i][5] = my;
   mItem.item[i][6] = mx;
   mItem.item[i][7] = my;
   mItem.item[i][8] = mw;
   mItem.item[i][9] = mh;

   mItem.item[i][12] = 2; // display time
   mMiscFnx.set_int_3216(mItem.item[i][13], 15, mcol); // set text and frame colors
   mItem.mMessageText.set_text(i, msg);
}


void mwLevel::create_platform_helper(int x, int y, int w, int h)
{

   // create trigger 1
   int i = mItem.get_empty_item(PM_ITEM_TYPE_TRIGGER);
   mItem.item[i][3] |= PM_ITEM_TRIGGER_PLAYER;
   // mItem.item[i][3] |= PM_ITEM_TRIGGER_DRAW_ON;
   // mItem.item[i][3] &= ~PM_ITEM_TRIGGER_COLOR; // clear
   // mItem.item[i][3] |= (10 << 17); // set
   mItem.item[i][4] = x-45;
   mItem.item[i][5] = y-46;
   mItem.item[i][6] = x;
   mItem.item[i][7] = y-46;
   mItem.item[i][8] = w;
   mItem.item[i][9] = 40;
   int ev1 = mTriggerEvent.get_unused_pm_event();
   mItem.item[i][13] = ev1; // send when switching on


   // create trigger 2
   i = mItem.get_empty_item(PM_ITEM_TYPE_TRIGGER);
   mItem.item[i][3] |= PM_ITEM_TRIGGER_PLAYER;
   // mItem.item[i][3] |= PM_ITEM_TRIGGER_DRAW_ON;
   // mItem.item[i][3] &= ~PM_ITEM_TRIGGER_COLOR; // clear
   // mItem.item[i][3] |= (11 << 17); // set
   mItem.item[i][4] = x-70;
   mItem.item[i][5] = y-30;
   mItem.item[i][6] = x;
   mItem.item[i][7] = y-140;
   mItem.item[i][8] = w;
   mItem.item[i][9] = 140;
   int ev2 = mTriggerEvent.get_unused_pm_event();
   mItem.item[i][12] = ev2; // send always when off



   // create lift
   int lft = mLift.get_empty_lift();
   if (lft > -1)
   {
      mLift.clear_lift(lft);
      mLift.cur[lft].active = 1;
      mLift.cur[lft].draw_mode = 0;
      int flags = PM_LIFT_HIDE_LINES | PM_LIFT_SOLID_ITEM;

      int s = 0;
      mLift.stp[lft][s].type = PM_LIFT_STEP_TYPE_MOVE;
      mLift.stp[lft][s].flags = flags;
      mLift.stp[lft][s].color = 12;
      mLift.stp[lft][s].x = x;
      mLift.stp[lft][s].y = y;
      mLift.stp[lft][s].w = w;
      mLift.stp[lft][s].h = h;
      mLift.stp[lft][s].val = 1;

      s++;
      mLift.stp[lft][s].type = PM_LIFT_STEP_TYPE_WAIT_EVENT;
      mLift.stp[lft][s].flags = flags;
      mLift.stp[lft][s].color = 11;
      mLift.stp[lft][s].x = x;
      mLift.stp[lft][s].y = y;
      mLift.stp[lft][s].w = w;
      mLift.stp[lft][s].h = h;
      mLift.stp[lft][s].val = ev1;

      s++;
      mLift.stp[lft][s].type = PM_LIFT_STEP_TYPE_WAIT_TIMER;
      mLift.stp[lft][s].flags = flags;
      mLift.stp[lft][s].color = 11;
      mLift.stp[lft][s].x = x;
      mLift.stp[lft][s].y = y;
      mLift.stp[lft][s].w = w;
      mLift.stp[lft][s].h = h;
      mLift.stp[lft][s].val = 2;

      s++;
      mLift.stp[lft][s].type = PM_LIFT_STEP_TYPE_MOVE;
      mLift.stp[lft][s].flags = flags | PM_LIFT_SOLID_PLAYER;
      mLift.stp[lft][s].color = 10;
      mLift.stp[lft][s].x = x;
      mLift.stp[lft][s].y = y;
      mLift.stp[lft][s].w = w;
      mLift.stp[lft][s].h = h;
      mLift.stp[lft][s].val = 1;

      s++;
      mLift.stp[lft][s].type = PM_LIFT_STEP_TYPE_WAIT_EVENT;
      mLift.stp[lft][s].flags = flags | PM_LIFT_SOLID_PLAYER;
      mLift.stp[lft][s].color = 10;
      mLift.stp[lft][s].x = x;
      mLift.stp[lft][s].y = y;
      mLift.stp[lft][s].w = w;
      mLift.stp[lft][s].h = h;
      mLift.stp[lft][s].val = ev2;
      
      s++;
      mLift.stp[lft][s].type = PM_LIFT_STEP_TYPE_END;
      mLift.stp[lft][s].flags = flags | PM_LIFT_SOLID_PLAYER;
      mLift.stp[lft][s].color = 10;
      mLift.stp[lft][s].x = x;
      mLift.stp[lft][s].y = y;
      mLift.stp[lft][s].w = w;
      mLift.stp[lft][s].h = h;
      mLift.stp[lft][s].val = 0;


      s++;
      mLift.cur[lft].num_steps = s;


   }
}

void mwLevel::create_area_msg(int area)
{
   // don't draw for escape area if still locked
   if (area == 6 && overworld_area_array[6].locked) return;


   int col = overworld_area_array[area].color;

   // get dimensions of area
   float ax1 = overworld_area_array[area].x;
   float axc = ax1 + (float)overworld_area_array[area].w/2;

   float ay1 = overworld_area_array[area].y;
   float ay2 = ay1 + overworld_area_array[area].h;


   // message size and position
   int mw = 95;
   int mh =  23;
   int mx = axc*20 - mw/2;
   int my = ay1*20;


   // area 1 is a bit lower to avoid the title message
   if (area == 1) my += 59;

   // areas 2-6 are 10 pixels up from top of area
   if (area > 1 && area < 7) my -=10;


   // create always on message with area name
   create_msg_helper(mx-20, my, mx, my, mw, mh, col, PM_ITEM_MESSAGE_FRAME4 + PM_ITEM_MESSAGE_SHOW_ALWAYS, overworld_area_array[area].name);


   // create level stats area message and trigger to display it
   char msg[80];
   sprintf(msg, "Level Statistics Area:%d", area);
   create_msg_helper_trigger(mx, my-66, mw, 60, 0, axc*20, my+mh+1, 0, 0, col, PM_ITEM_MESSAGE_FRAME4, msg );


   // create a platform to stand on to trigger the area stats message
   // it is a lift that is initially transparent to player, but becomes solid when triggered
   create_platform_helper(axc*20-40, my, 80, 20);



   // create trigger and message for what needs to be completed to unlock next area
   // -----------------------------------------------------------------------------

   // trigger position
   int tw = 160;
   int tx = (axc*20) - tw/2;
   int th = 20;
   int ty = (ay2-2)*20;

   // message position
   mw = 190;
   mx = (axc*20) - mw / 2;
   mh =  29;
   my = ay2 * 20;

   if (area == 1 && overworld_area_array[2].visible == 0)
   {
      create_msg_helper_trigger(tx, ty, tw, th, 0, mx, my, mw, mh, col, PM_ITEM_MESSAGE_FRAME4, "Complete 2 Surface\nlevels to unlock");
   }
   if (area == 2 && overworld_area_array[3].visible == 0)
   {
      create_msg_helper_trigger(tx, ty, tw, th, 0, mx, my, mw, mh, col, PM_ITEM_MESSAGE_FRAME4, "Complete 4 Outskirts\nlevels to unlock");
   }
   if (area == 3 && overworld_area_array[4].visible == 0)
   {
      create_msg_helper_trigger(tx, ty, tw, th, 0, mx, my, mw, mh, col, PM_ITEM_MESSAGE_FRAME4, "Complete 6 Suburbs\nlevels to unlock");
   }
   if (area == 4 && overworld_area_array[5].visible == 0)
   {
      create_msg_helper_trigger(tx, ty, tw, th, 0, mx, my, mw, mh, col, PM_ITEM_MESSAGE_FRAME4, "Complete 8 Downtown\nlevels to unlock");
   }
   if (area == 5 && overworld_area_array[6].locked == 1)
   {
      create_msg_helper_trigger(tx, ty, tw, th, 0, mx, my, mw, mh, col, PM_ITEM_MESSAGE_FRAME4, "Complete all Dungeon\nlevels to unlock");
   }
}




// creates an invisible door set from x1,y1 to x2,x2
// tile is usually an arrow pointing in the direction of the move
// enter_type can be (0-immediate, 1 = up, 2 = down)
void mwLevel::create_door_helper(int x1, int y1, int x2, int y2, int enter_type, int tile)
{
   // add tile
   mLevel.l[x1][y1] = tile;

   // create 2 door items
   int i0 = mItem.get_empty_item(PM_ITEM_TYPE_DOOR);
   int i1 = mItem.get_empty_item(PM_ITEM_TYPE_DOOR);

   // main door
   mItem.item[i0][1] = i1; // linked dest item
   mItem.item[i0][2] = PM_ITEM_FLAG_STATIONARY;
   mItem.item[i0][4] = x1*20; // x
   mItem.item[i0][5] = y1*20; // y
   mItem.item[i0][6] = enter_type; // door entry type
   mItem.item[i0][8] = 0; // hidden
   mItem.item[i0][10] = 100; // scale

   // exit
   mItem.item[i1][1] = -1;  // no exit link
   mItem.item[i1][2] = PM_ITEM_FLAG_STATIONARY;
   mItem.item[i1][4]  = x2*20; // x
   mItem.item[i1][5]  = y2*20; // y
   mItem.item[i1][8]  = 0; // hidden
   mItem.item[i1][10] = 100; // scale

}



// only ever called from load level after loading level 1
// completely erases and recreates level (then why do I even bother loading first?)
void mwLevel::set_overworld_barriers()
{
   //printf("void mwLevel::set_overworld_barriers()\n");

   // fully clear the level
   zero_level_data();

   // copy visible areas from PM_OVERWORLD_BASE_LEVEL
   for (int i=1; i<10; i++)
      if (overworld_area_array[i].visible)
         mEditSelection.copy_area_from_l2(PM_OVERWORLD_BASE_LEVEL, overworld_area_array[i].x, overworld_area_array[i].y, overworld_area_array[i].w, overworld_area_array[i].h);


   // for some reason I have to do all the copying first, then modify
   // bad things happen if I try to copy then modify in the same iteration loop


   // modify visible areas
   for (int i=1; i<10; i++)
      if (overworld_area_array[i].visible)
      {
         // create msg
         create_area_msg(i);

         // add side to side doors
         // only for areas 1 - 5
         if (i >= 1 && i <= 5)
         {
            int y = overworld_area_array[i].y + overworld_area_array[i].h - 2;
            create_door_helper(0,  y,  97, y, 0, 11);
            create_door_helper(99, y,   2, y, 0, 12);
         }

         // remove blocks from bottom of area above and create doors from area above
         // only for areas 2 - 5
         if (i >= 2 && i <= 5)
         {
            // top y position of this area
            int y = overworld_area_array[i].y;

            // remove blocks from bottom of area above
            for (int x=46; x<54; x++) mLevel.l[x][y-1] = 0;

            // add doors from area above
            create_door_helper(1,  y-2, 1,  y+2, 2, 15);
            create_door_helper(98, y-2, 98, y+2, 2, 15);
         }

         // if escape area is unlocked,
         // remove blocks from bottom of area above
         if (i == 6 && !overworld_area_array[6].locked) // escape
         {
            // top y position of this area
            int y = overworld_area_array[i].y;

            // remove blocks from bottom of area above
            for (int x=46; x<54; x++) mLevel.l[x][y-1] = 0;
         }
      }



   // escape is complete
   if (overworld_area_array[7].visible)
   {

      // remove blocks from escape area
      for (int y=52; y<62; y++)
         for (int x=36; x<42; x++) mLevel.l[x][y] = 0;

      for (int y=52; y<62; y++)
         for (int x=58; x<64; x++) mLevel.l[x][y] = 0;

      // top y position of escape area
      int y = overworld_area_array[6].y;

      // add doors from dungeon down to open area below
      create_door_helper(1,  y-2, 1,  y+2, 2, 15);
      create_door_helper(98, y-2, 98, y+2, 2, 15);

      // side to side doors above dev demo
      y = overworld_area_array[8].y - 1;
      create_door_helper(0,  y,  97, y, 0, 11);
      create_door_helper(99, y,   2, y, 0, 12);

      // side to side doors for dev demo
      y = overworld_area_array[8].y + overworld_area_array[8].h - 2;
      create_door_helper(0,  y,  97, y, 0, 11);
      create_door_helper(99, y,   2, y, 0, 12);
   }

   // save overworld level
   save_level(PM_OVERWORLD_LEVEL);

   // update overworld level icon ... only local player and server (but not headless server)
   if (!mMain.headless_server && !mNetgame.ima_client) mLevelIcons.update_level_icon(PM_OVERWORLD_LEVEL);

}



// fills the area array (used only to control the order of levels in each area for stat listings)
// another possible use could be to unlock levels in a certain order (but I don't do that anymore)
// also with this approach I could have the same level in more than one area
// but that would break returning to a specific gate based on level and probably would not play nice with stats
void mwLevel::fill_area_array(int area, int xasc, int &aai)
{
   int results_array[100][3] = { 0 };
   int results_array_index = 0;

   int x1 = overworld_area_array[area].x * 20;
   int y1 = overworld_area_array[area].y * 20;
   int x2 = x1 + overworld_area_array[area].w * 20;
   int y2 = y1 + overworld_area_array[area].h * 20;

   // find all gates in the area
   for(int i=0; i<500; i++)
      if ((mItem.item[i][0] == PM_ITEM_TYPE_GATE) && (mItem.item[i][4] >= x1) && (mItem.item[i][4] <= x2) && (mItem.item[i][5] >= y1) && (mItem.item[i][5] <= y2))
      {
         results_array[results_array_index][0] = mItem.item[i][6]; // level num
         results_array[results_array_index][1] = mItem.item[i][4]; // x
         results_array[results_array_index][2] = mItem.item[i][5]; // y
         results_array_index++;
      }

   // sort results by x position
   int swap_flag = 1;
   while (swap_flag)
   {
      swap_flag = 0;
      for(int i=0; i<results_array_index-1; i++)
         if ( ((xasc == 1) && (results_array[i][1] > results_array[i+1][1])) || ((xasc == 0) && (results_array[i][1] < results_array[i+1][1])) )  // sort by x position, ascending or desc
         {
            swap_flag = 1;
            for (int k=0; k<3; k++)
            {
               results_array[99 ][k]  = results_array[i  ][k];  // use 99 for temp swap
               results_array[i  ][k]  = results_array[i+1][k];
               results_array[i+1][k]  = results_array[99 ][k];
            }
         }
   }


   // sort results by y position
   swap_flag = 1;
   while (swap_flag)
   {
      swap_flag = 0;
      for(int i=0; i<results_array_index-1; i++)
         if (results_array[i][2] > results_array[i+1][2])  // sort by y position, ascending
         {
            swap_flag = 1;
            for (int k=0; k<3; k++)
            {
               results_array[99 ][k]  = results_array[i  ][k];  // use 99 for temp swap
               results_array[i  ][k]  = results_array[i+1][k];
               results_array[i+1][k]  = results_array[99 ][k];
            }
         }
   }
   // add to area array
   for (int i=0; i<results_array_index; i++)
   {
      area_array[aai][0] = results_array[i][0];
      area_array[aai][1] = area;
      aai++;
   }
}



void mwLevel::overworld_area_array_add(int area, const char* name, int color, int visible, int locked, int x, int y, int w, int h)
{
   sprintf(overworld_area_array[area].name, "%s", name);
   overworld_area_array[area].color = color;
   overworld_area_array[area].visible = visible;
   overworld_area_array[area].locked = locked;
   overworld_area_array[area].x = x;
   overworld_area_array[area].y = y;
   overworld_area_array[area].w = w;
   overworld_area_array[area].h = h;

   int x1 = x*20;
   int x2 = (x+w)*20;
   int y1 = y*20;
   int y2 = (y+h)*20;

   // find all gates in the area and set data[lev].area
   for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
      if ((mItem.item[i][0] == PM_ITEM_TYPE_GATE) && (mItem.item[i][4] >= x1) && (mItem.item[i][4] <= x2) && (mItem.item[i][5] >= y1) && (mItem.item[i][5] <= y2))
         data[mItem.item[i][6]].area = area;
}


// adds areas to overworld_area_array
// searches the base overworld level for gates in areas
void mwLevel::fill_overworld_area_array()
{
   // load base overworld level
   load_level_by_number(PM_OVERWORLD_BASE_LEVEL, 1, 0);

   overworld_area_array_add(1, "Surface",     9,    1, 0,    0,  0,   100,  12);
   overworld_area_array_add(2, "Outskirts",   13,   0, 0,    0,  12,  100,  10);
   overworld_area_array_add(3, "Suburbs",      6,   0, 0,    0,  22,  100,  10);
   overworld_area_array_add(4, "Downtown",     7,   0, 0,    0,  32,  100,  10);
   overworld_area_array_add(5, "Dungeon",      8,   0, 0,    0,  42,  100,  10);
   overworld_area_array_add(6, "Escape",      10,   0, 1,   34,  52,   32,  12);
   overworld_area_array_add(7, "Extra",       11,   0, 0,    2,  67,   39,  23);
   overworld_area_array_add(8, "Dev Demo",     8,   0, 0,    0,  90,  100,  10);
   overworld_area_array_add(9, "PVP Bomb",    14,   0, 0,    77, 77,   18,  14);

   // print all levels and areas they belong to
//   for (int i=0; i<100; i++) printf("level:%d - area:%d\n", i, data[i].area);

   // fills the area array (used only to control the order of levels in each area for stat listings)
   int aai = 0;
   for (int area=1; area<10; area++) fill_area_array(area, 1, aai);
}



void mwLevel::data_helper(int i, int time_par, const char *name)
{
   strcpy(data[i].level_name, name);
   data[i].time_par = time_par;
}

void mwLevel::set_level_names_and_par_time()
{
   data_helper(  1,      0,   "Overworld Map");
   data_helper(  2,   4800,   "Switch Nest");         // 2:00 demo 1:35
   data_helper(  3,   1400,   "Blue Key Fall");       // 0:35 demo 0:27.9
   data_helper(  4,   7200,   "Switch Puzzle");       // 3:00 demo 2:20
   data_helper(  5,   6400,   "Kill Kill Kill");      // 2:40 demo 2:18
   data_helper(  6,   9600,   "Breakable");           // 4:00 demo 2:58
   data_helper(  7,   2400,   "Its a Trap");          // 1:00 demo 0:46.5
   data_helper(  8,   8400,   "Switch Pit");          // 3:30 demo 2:52
   data_helper(  9,   3200,   "Bomb Run");            // 1:20 demo 0:55.7
   data_helper( 10,   9600,   "The Dead Zone");       // 4:00 demo 3:15
   data_helper( 11,  14400,   "Good and Evil");       // 6:00 demo 4:45
   data_helper( 12,  16800,   "Bucket of Bad");       // 7:00 demo 6:10
   data_helper( 13,  14400,   "Falling Arrows");      // 6:00 demo 4:41
   data_helper( 14,    600,   "Block Puzzle");        // 0:15 demo 0:08.8
   data_helper( 15,   1800,   "Smash");               // 0:45 demo 0:34.1
   data_helper( 16,  14400,   "Big Apple");           // 6:00 demo 4:01
   data_helper( 17,  16800,   "Little Rocket");       // 7:00 demo 5:08
   data_helper( 18,  12000,   "Incinerator");         // 5:00 demo 4:04
   data_helper( 19,  16800,   "Crazy Like a Fox");    // 7:00 demo 5.24
   data_helper( 20,   7200,   "Strange Things");      // 3:00 demo 2:22
   data_helper( 21,   9600,   "Long One");            // 4:00 demo 3:22
   data_helper( 22,   4800,   "Rocket Stew");         // 2:00 demo 1:28
   data_helper( 23,  19200,   "Amazing");             // 8:00 demo 5:58
   data_helper( 24,   7200,   "Wendy");               // 3:00 demo 2:26
   data_helper( 25,  10400,   "Psycho Killer");       // 4:20 demo 4:00
   data_helper( 26,   4800,   "Long Fall");           // 2:00 demo 1:06
   data_helper( 27,   9600,   "Too Many Lifts");      // 4:00 demo 2:59
   data_helper( 28,   3600,   "Nowhere to Stand");    // 1:30 demo 0:49.2
   data_helper( 29,  13200,   "Brain Trust");         // 5:30 demo 3:58
   data_helper( 30,   7200,   "Coral Cave");          // 3:00 demo 2:30
   data_helper( 31,  19200,   "Beginnings");          // 8:00 demo 6:03
   data_helper( 32,   9600,   "Silver Cake");         // 4:00 demo 3:19
   data_helper( 33,   6000,   "Kates Gate");          // 2:30 demo 2:06
   data_helper( 34,   3600,   "Crush");               // 1:30 demo 1:04
   data_helper( 35,  12000,   "Bomb Toss");           // 5:00 demo 3:36
   data_helper( 37,   6000,   "Cannon Bees");         // 2:30 demo 2:21
   data_helper( 36,   4800,   "Spike Cave");          // 2:00 demo 1:38
   data_helper( 38,   3200,   "Come Over");           // 1:20 demo 1:06
   data_helper( 39,   9600,   "Ender");               // 4:00 demo 3:27
   data_helper( 64,  12000,   "Escape Rocket!");      // 5:00 demo 4:38


   // ---------------------------------------
   // Extra Levels
   // ---------------------------------------
   data_helper( 70,   4000,   "Gauntlet");            // 1:40 demo 1:38
   data_helper( 71,   4200,   "Edward");              // 1:45 demo 1:05
   data_helper( 72,  16800,   "Cloner Chain");        // 7:00 demo 6:14
   data_helper( 73,   4800,   "Cathedral");           // 2:00 demo 1:45
   data_helper( 74,   1800,   "Chimney of Death");    // 0:45 demo 0:28.6
   data_helper( 75,   2400,   "Bucket List");         // 1:00 demo 0:38.8
   data_helper( 76,   2400,   "Begin Again");         // 1:00 demo 0:27.1
   data_helper( 77,   2400,   "Mayhem");              // 1:00 demo 0:41.8
   data_helper( 78,   9600,   "Rocket Square");       // 4:00 demo 2:37
   data_helper( 79,   1600,   "Welcome");             // 0:40 demo 0:30.2
   data_helper( 80,   3600,   "Boules");              // 1:30 demo 1:07
   data_helper( 81,   8400,   "Lifts With Names");    // 3:30 demo 2:59
   data_helper( 82,   2400,   "Old Training");        // 1:00 demo 0:31.9
   data_helper( 83,   7200,   "Ancient Ruins");       // 3:00 demo 1:59
   data_helper( 84,   9600,   "Zaiden");              // 4:00 demo 2:44
   data_helper( 85,   7200,   "Valentine");           // 3:00 demo 2:43

   data_helper( 95,   2400,   "Bomb Toss");           // 2:00 demo not done
   data_helper( 96,   2400,   "Bomb Toss 2");         // 2:00 demo not done

   // ---------------------------------------
   // Training Levels
   // ---------------------------------------
   data_helper(101,   1200,   "Training 1");          // 0:30 demo 0:21.2
   data_helper(102,   4800,   "Training 2");          // 2:00 demo 0:53.4
   data_helper(103,   8400,   "Training 3");          // 3:30 demo 2:12
   data_helper(104,   6000,   "Training 4");          // 2:30 demo 1:14
   data_helper(105,   3600,   "Training 5");          // 1:30 demo 0:52.8
   data_helper(106,   6000,   "Bomb Intro");          // 2:30 demo 1:35
   data_helper(107,    800,   "Sacrifice");           // 0:20 demo 0:13.3
   data_helper(108,   1000,   "One Cannon");          // 0:25 demo 0:21.9

   // ---------------------------------------
   // Dev Demo Levels
   // ---------------------------------------
   data_helper(120,   4800,   "Doors");                // 2:00 demo 1:48
   data_helper(121,   3600,   "Triggers Timers");      // 1:30 demo 1:26
   data_helper(122,   2400,   "Alter Tiles");          // 1:00 demo 0:28.4
   data_helper(123,   3600,   "Damage Area");          // 1:30 demo 1:24
   data_helper(124,   2400,   "Orbs");                 // 1:00 demo 0:51.8
   data_helper(125,   4800,   "Archwagons");           // 2:00 demo 1:51
   data_helper(126,    800,   "Trakbots");             // 0:20 demo 0:18.9
   data_helper(127,   3600,   "Bouncers Cannons");     // 1:30 demo 1:11
   data_helper(128,   1800,   "Cloners");              // 0:45 demo 0:35.8
   data_helper(129,   1800,   "Vinepods");             // 0:45 demo 0:37.7
   data_helper(130,   3600,   "Blokwalks");            // 1:30 demo 0:36.4
   data_helper(131,    600,   "Flappers");             // 0:15 demo 0:03.9
   data_helper(132,   3600,   "Jumpworms");            // 1:30 demo 1:18
   data_helper(133,   3600,   "Lifts");                // 1:30 demo 1:11
}



void mwLevel::reset_level_data()
{
   clear_data();
   load_level_by_number(mLevel.play_level, 0, 0); // reload play level
}

void mwLevel::clear_data()
{
   mSql.execute_sql("DELETE FROM play_data", mSql.db_play_data);

   mPlayer.syn[0].overworld_last_touched_gate_level = 0; // no gate will be found and player will start from start block
   mConfig.save_config(PM_CFG_SAVE_OVERWORLD_GATE_LAST_TOUCHED);


   for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
   {
      area_array[i][0] = 0;
      area_array[i][1] = 0;
   }

   for (int i=0; i<20; i++)
   {
      strcpy(overworld_area_array[i].name, "");
      overworld_area_array[i].color = 0;
      overworld_area_array[i].visible = 0;
      overworld_area_array[i].locked = 0;
      overworld_area_array[i].x = 0;
      overworld_area_array[i].y = 0;
      overworld_area_array[i].w = 0;
      overworld_area_array[i].h = 0;
   }

   for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
   {
      strcpy(data[i].level_name, "");
      data[i].status = 1;
      data[i].area = 0;
      data[i].time_par = 0;
      data[i].time_best = 0;
      data[i].time_best_all_coins = 0;
      data[i].time_worst = 0;
      data[i].time_average = 0;
      data[i].time_total = 0;
      data[i].times_played = 0;
      data[i].times_beat = 0;
      data[i].times_quit = 0;
      data[i].min_respawns = 0;
      data[i].max_coins_collected = 0;
      data[i].max_enemies_killed = 0;
      data[i].tot_coins = 0;
      data[i].min_enemies_left = 0;
   }

   set_level_names_and_par_time();
   fill_overworld_area_array();

   // load all levels to get purple coin counts
   for (int lv=1; lv<PM_MAX_LEVEL_NUM; lv++)
      if (mLevel.load_level_by_number(lv, 1, 1))
         for (int i=0; i<500; i++)
            if ((mItem.item[i][0] == PM_ITEM_TYPE_BONUS) && (mItem.item[i][6] == 1)) data[lv].tot_coins++;

   load_level_by_number(1, 1, 0); // load overworld level to force initial setup
   save_data();
   level_stats_bmp_msg_type = 0;
}

void mwLevel::load_data()
{
   FILE *fp =fopen("data/level_data.pm","rb");
   if (fp)
   {
      fread(data,                  sizeof(data),                   1, fp);
      fread(overworld_area_array,  sizeof(overworld_area_array),   1, fp);
      fread(area_array,            sizeof(area_array),             1, fp);
      fclose(fp);
   }
   else
   {
      printf("Error loading data/level_data.pm, recreating....\n");
      clear_data();
   }
}

void mwLevel::save_data()
{
   FILE *fp =fopen("data/level_data.pm","wb");
   if (fp)
   {
      fwrite(data,                  sizeof(data),                   1, fp);
      fwrite(overworld_area_array,  sizeof(overworld_area_array),   1, fp);
      fwrite(area_array,            sizeof(area_array),             1, fp);
      fclose(fp);
      return;
   }
   mInput.m_err("Error saving level_data.pm");
}

void mwLevel::unlock_all_levels_and_areas()
{
   // only change levels that were locked to start with
   // this does nothing as of 20261212, I do not use levels locked
   //for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
     // if (data[i].status < 1) data[i].status = 1;

   // make all areas visible and unlocked
   for (int i=1; i<10; i++)
   {
      overworld_area_array[i].visible = 1;
      overworld_area_array[i].locked = 0;
   }
   save_data();
   level_stats_bmp_msg_type = 0;                  // to force recreation
   load_level_by_number(mLevel.play_level, 0, 0); // reload play level
}

