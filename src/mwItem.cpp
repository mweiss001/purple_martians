// mwItem.cpp

#include "pm.h"
#include "mwLevel.h"
#include "mwFont.h"
#include "mwBitmap.h"
#include "mwColor.h"
#include "mwLoop.h"
#include "mwMiscFnx.h"
#include "mwGameEvent.h"
#include "mwSolid.h"
#include "mwDemoMode.h"
#include "mwDemoRecord.h"
#include "mwLog.h"


void mwItem::initialize()
{
   strcpy(item_name[0],                       "item_empty");
   strcpy(item_name[PM_ITEM_TYPE_DOOR],       "Door");
   strcpy(item_name[PM_ITEM_TYPE_BONUS],      "Bonus");
   strcpy(item_name[PM_ITEM_TYPE_EXIT],       "Exit");
   strcpy(item_name[PM_ITEM_TYPE_KEY],        "Key");
   strcpy(item_name[PM_ITEM_TYPE_START],      "Start");
   strcpy(item_name[PM_ITEM_TYPE_ORB],        "Orb");
   strcpy(item_name[PM_ITEM_TYPE_MINE],       "Mine");
   strcpy(item_name[PM_ITEM_TYPE_BOMB],       "Bomb");
   strcpy(item_name[PM_ITEM_TYPE_TRIGGER],    "Trigger");
   strcpy(item_name[PM_ITEM_TYPE_MESSAGE],    "Message");
   strcpy(item_name[PM_ITEM_TYPE_ROCKET],     "Rocket");
   strcpy(item_name[12],                      "undef");
   strcpy(item_name[PM_ITEM_TYPE_TIMER],      "Timer");
   strcpy(item_name[PM_ITEM_TYPE_SWITCH],     "Switch");
   strcpy(item_name[PM_ITEM_TYPE_SPRING],     "Sproingy");
   strcpy(item_name[PM_ITEM_TYPE_ALTERTILES], "Alter Tiles");
   strcpy(item_name[PM_ITEM_TYPE_DAMAGEAREA], "Damage Area");
   strcpy(item_name[PM_ITEM_TYPE_GATE],       "Gate");
   strcpy(item_name[PM_ITEM_TYPE_HIDER],      "Hider");


   item_tile[0]                       = 0;
   item_tile[PM_ITEM_TYPE_DOOR]       = 448;
   item_tile[PM_ITEM_TYPE_BONUS]      = 304;
   item_tile[PM_ITEM_TYPE_EXIT]       = 398;
   item_tile[PM_ITEM_TYPE_KEY]        = 272;
   item_tile[PM_ITEM_TYPE_START]      = 383;
   item_tile[PM_ITEM_TYPE_ORB]        = 418;
   item_tile[PM_ITEM_TYPE_MINE]       = 456;
   item_tile[PM_ITEM_TYPE_BOMB]       = 538;
   item_tile[PM_ITEM_TYPE_TRIGGER]    = 991;
   item_tile[PM_ITEM_TYPE_MESSAGE]    = 256;
   item_tile[PM_ITEM_TYPE_ROCKET]     = 249;
   item_tile[12]                      = 825; // not used
   item_tile[PM_ITEM_TYPE_TIMER]      = 987;
   item_tile[PM_ITEM_TYPE_SWITCH]     = 745;
   item_tile[PM_ITEM_TYPE_SPRING]     = 237;
   item_tile[PM_ITEM_TYPE_ALTERTILES] = 989;
   item_tile[PM_ITEM_TYPE_DAMAGEAREA] = 988;
   item_tile[PM_ITEM_TYPE_HIDER]      = 476;
   item_tile[PM_ITEM_TYPE_GATE]       = 135;

}

// does the item type have a secondary position at 6,7?
int mwItem::item_secondary67(int type)
{
   if (type == PM_ITEM_TYPE_KEY)        return 1;
   if (type == PM_ITEM_TYPE_TRIGGER)    return 1;
   if (type == PM_ITEM_TYPE_MESSAGE)    return 1;
   if (type == PM_ITEM_TYPE_TIMER)      return 1;
   if (type == PM_ITEM_TYPE_SWITCH)     return 1;
   if (type == PM_ITEM_TYPE_ALTERTILES) return 1;
   if (type == PM_ITEM_TYPE_DAMAGEAREA) return 1;
   if (type == PM_ITEM_TYPE_HIDER)      return 1;
   return 0;
}

int mwItem::item_secondary67_hires(int type)
{
   if (type == PM_ITEM_TYPE_TRIGGER)    return 1;
   if (type == PM_ITEM_TYPE_MESSAGE)    return 1;
   if (type == PM_ITEM_TYPE_TIMER)      return 1;
   if (type == PM_ITEM_TYPE_DAMAGEAREA) return 1;
   if (type == PM_ITEM_TYPE_HIDER)      return 1;
   return 0;
}



void mwItem::set_initial_positons()
{
   for (int x=0; x<500; x++)
      if (item[x][0]) // only if active set x y
      {
         itemf[x][0] = item[x][4];
         itemf[x][1] = item[x][5];
      }
}


void mwItem::draw_items()
{
   for (int i=0; i<500; i++)
      if (item[i][0]) draw_item(i, 0, 0, 0);
}

void mwItem::draw_item(int i, int custom, int x, int y)
{
   int type = item[i][0];
   int shape = item[i][1];                               // get shape
   if (shape > 999) shape = mBitmap.zz[0][shape-1000];   // ans
   if (!custom)
   {
      x = itemf[i][0];
      y = itemf[i][1];
   }

   int drawn = 0;
   if (type == PM_ITEM_TYPE_DOOR)         drawn = draw_door         (i, x, y, custom);
   if (type == PM_ITEM_TYPE_BONUS)        drawn = draw_bonus        (i, x, y, shape);
   if (type == PM_ITEM_TYPE_EXIT)         drawn = draw_exit         (i, x, y, shape);
   if (type == PM_ITEM_TYPE_KEY)          drawn = draw_key          (i, x, y, shape);
   if (type == PM_ITEM_TYPE_START)        drawn = draw_start        (i, x, y, shape);
   if (type == PM_ITEM_TYPE_ORB)          drawn = draw_orb          (i, x, y);
   if (type == PM_ITEM_TYPE_BOMB)         drawn = draw_bomb         (i, x, y, shape);
   if (type == PM_ITEM_TYPE_TRIGGER)      drawn = draw_trigger      (i, x, y, custom);
   if (type == PM_ITEM_TYPE_MESSAGE)      drawn = draw_pmsg         (i, x, y, custom);
   if (type == PM_ITEM_TYPE_ROCKET)       drawn = draw_rocket       (i, x, y, shape);
   if (type == PM_ITEM_TYPE_TIMER)        drawn = draw_timer        (i, x, y, custom);
   if (type == PM_ITEM_TYPE_ALTERTILES)   drawn = draw_alter_tiles  (i, x, y);
   if (type == PM_ITEM_TYPE_DAMAGEAREA)   drawn = draw_damage_area  (i, x, y, custom);
   if (type == PM_ITEM_TYPE_HIDER)        drawn = draw_hider        (i, x, y, shape);
   if (type == PM_ITEM_TYPE_LIT_ROCKET)   drawn = draw_rocket       (i, x, y, shape);
   if (type == PM_ITEM_TYPE_LIT_BOMB)     drawn = draw_lit_bomb     (i);
   if (type == PM_ITEM_TYPE_GATE)         drawn = draw_gate         (i, x, y, custom);
   if (type == PM_ITEM_TYPE_MESSAGE)
   {
      // skip drawing level stats message here, do it later
      if (strncmp(mMessageText.get_text(i).c_str(), "Level Statistics", 16) == 0) drawn = 1;
      else                                drawn = draw_pmsg         (i, x, y, custom);
   }

   // default draw if nothing else has drawn it up to now
   if (!drawn) al_draw_bitmap(mBitmap.sprite[shape], x, y, 0);

   // if item is expiring show how many seconds left it has
   if (!mLoop.level_editor_running)
   {
      if ((item[i][14]>10) && (type != PM_ITEM_TYPE_TRIGGER) && (type != PM_ITEM_TYPE_TIMER) && (type != PM_ITEM_TYPE_ALTERTILES) && (type != PM_ITEM_TYPE_DAMAGEAREA))
         al_draw_textf(mFont.pixl, mColor.pc[15], x+10, y-10, ALLEGRO_ALIGN_CENTER, "%d", 1 + (item[i][14] - 10) / 40);
   }
}

int mwItem::draw_bonus(int i, int x, int y, int shape)
{
   if ((item[i][6] == 1) && (mLoop.frame_num > 0)) // purple coin
   {
      if (mLoop.state[0] == PM_PROGRAM_STATE_GAME_LOOP_RUN) return 1; // purple coin custom draw when game running
      if ((mLoop.state[0] == PM_PROGRAM_STATE_DEMO_RECORD) && (mDemoRecord.play)) return 1;
      if (mDemoMode.play_mode_active) return 1; // demo mode is playing
   }
   return 0;
}


void mwItem::draw_purple_coin_screen_direct(int i)
{
   float ex1=0, ey1=0;
   m_parent.calc_actual_screen_position(itemf[i][0]+10, itemf[i][1]+10, ex1, ey1);
   mBitmap.spin_shape2(item[i][1], ex1, ey1, 0.8, 0.5, 40);
}

bool mwItem::is_item_being_carried(int i)
{
   for (int p=0; p<NUM_PLAYERS; p++)
      if (m_parent.mPlayer.syn[p].active)
         if ((!m_parent.mPlayer.syn[p].paused) || (m_parent.mPlayer.syn[p].paused && m_parent.mPlayer.syn[p].paused_type == PM_PLAYER_PAUSED_TYPE_DOOR_MOVE))
            if (i == m_parent.mPlayer.syn[p].carry_item-1) return true;

   return false;
}

bool mwItem::is_item_carryable(int i)
{
   // this is an exception to make it work like the legacy mode used to
   // the normal expected way would be:
   //if (type == PM_ITEM_TYPE_ROCKET && flags & PM_ITEM_ROCKET_PLAYER_RIDE) return true;
   // but that breaks all demo levels that use rockets

   int type = item[i][0];
   int flags = item[i][2];

   if (type == PM_ITEM_TYPE_ROCKET)
   {
      // old -2 was carryable always
      if (flags & PM_ITEM_FLAG_CARRY_THROUGH_DOOR) return true;

      // old 0 or 1 was not carryable until lit
      else return false;
   }
   if (type == PM_ITEM_TYPE_LIT_ROCKET)
   {
      if (flags & PM_ITEM_FLAG_CARRYABLE) return true;
      else return false;
   }


   return item[i][2] & PM_ITEM_FLAG_CARRYABLE;
}

bool mwItem::is_item_carryable_through_door(int i)
{
   return item[i][2] & PM_ITEM_FLAG_CARRY_THROUGH_DOOR;
}

bool mwItem::is_item_moveable(int i, int type)
{
   return !(item[i][2] & PM_ITEM_FLAG_STATIONARY);
}





void mwItem::move_items()
{
   for (int i=0; i<500; i++)
      if (item[i][0])
      {
         int type = item[i][0];
         int x = itemf[i][0];
         int y = itemf[i][1];


         // check for out of bounds
         if ((x<0) || (x>1980) || (y<0) || (y>1980))
         {
            // default action is delete
            int action = 1;

            // never delete start, clamp instead
            if (type == PM_ITEM_TYPE_START) action = 2;

            // don't do anything with doors on overworld
            if ((type == PM_ITEM_TYPE_DOOR) && (mLevel.last_level_loaded == 1)) action = 0;

            if (action == 1)
            {
               printf("l:%d - frame:%d  item:%d item_type:%d [%s] out of bounds (x:%d y:%d) - deleting!\n", mLevel.play_level, mLoop.frame_num, i, item[i][0], item_name[item[i][0]], x, y);
               item[i][0] = 0; // remove if out of bounds
            }
            if (action == 2)
            {
               mMiscFnx.enforce_limits(itemf[i][0], 0, 1980);
               mMiscFnx.enforce_limits(itemf[i][1], 0, 1980);
               x = itemf[i][0];
               y = itemf[i][1];
            }
         }





         if (type == PM_ITEM_TYPE_ORB)         proc_orb(i);
         if (type == PM_ITEM_TYPE_TRIGGER)     proc_trigger(i);
         if (type == PM_ITEM_TYPE_MESSAGE)     proc_pmsg(i);
         if (type == PM_ITEM_TYPE_TIMER)       proc_timer(i);
         if (type == PM_ITEM_TYPE_ALTERTILES)  proc_alter_tiles(i);
         if (type == PM_ITEM_TYPE_DAMAGEAREA)  proc_damage_area(i);
         if (type == PM_ITEM_TYPE_HIDER)       proc_hider(i);
         if (type == PM_ITEM_TYPE_LIT_BOMB)    proc_lit_bomb(i);
         if (type == PM_ITEM_TYPE_LIT_ROCKET)  proc_lit_rocket(i);
         if (type == PM_ITEM_TYPE_START)       proc_start(i);
         if ((type == PM_ITEM_TYPE_KEY) && (item[i][11] > 0)) proc_moving_key(i);


         // check for time to live
         bool ttl_check = 1;
         if (type == PM_ITEM_TYPE_TRIGGER)     ttl_check = 0;
         if (type == PM_ITEM_TYPE_TIMER)       ttl_check = 0;
         if (type == PM_ITEM_TYPE_ALTERTILES)  ttl_check = 0;
         if (type == PM_ITEM_TYPE_DAMAGEAREA)  ttl_check = 0;
         if (type == PM_ITEM_TYPE_GATE)        ttl_check = 0;
         if (type == PM_ITEM_TYPE_LIT_BOMB)    ttl_check = 0;

         if (ttl_check)
         {
            int ttl = item[i][14];
            if (ttl)
            {
               if (ttl < 11)       // start ans seq
               {
                  item[i][0] = PM_ITEM_TYPE_EXPIRING; // change to different type to prevent use
                  int sq = 10-ttl;
                  item[i][1] = mBitmap.zz[5+sq][74];
               }
               if (ttl == 1) item[i][0] = 0; // kill instantly
               item[i][14]--;
            }
         }

         if (is_item_moveable(i, type))
         {
            // if not being carried
            if (!is_item_being_carried(i))
            {
               // is item sticky
               bool sticky = 0;
               if ((type == PM_ITEM_TYPE_LIT_BOMB) && (item[i][11])) sticky = 1;


               // check for sticky bomb stuck to wall
               if ((sticky) && (is_item_stuck_to_wall(i)) )
               {
                  itemf[i][2] = 0;  // xinc
                  itemf[i][3] = 0;  // yinc
               }
               else
               {
                  // apply incs
                  itemf[i][0] += itemf[i][2];  // xinc
                  itemf[i][1] += itemf[i][3];  // yinc

                  // slow down xinc (friction)
                  if (itemf[i][2] > 0)
                  {
                     itemf[i][2] -= .01;                   // slow down +xinc
                     if (itemf[i][2] < 0) itemf[i][2] = 0; // set to zero if crosses zero
                  }
                  if (itemf[i][2] < 0)
                  {
                     itemf[i][2] += .01;                    // slow down -xinc
                     if (itemf[i][2] > 0) itemf[i][2] = 0; // set to zero if crosses zero
                  }

                  x = itemf[i][0];
                  y = itemf[i][1];

                  // moving right and hit wall
                  if ((itemf[i][2] > 0) && (mSolid.is_right_solid(x,y, 1, 3)))
                  {
                     if (!sticky) itemf[i][0] -= itemf[i][2];   // take back xinc
                     itemf[i][2] = 0;                           // stop
                  }

                  // moving left and hit wall
                  if ((itemf[i][2] < 0) && (mSolid.is_left_solid(x,y, 1, 3)))
                  {
                     if (!sticky) itemf[i][0] -= itemf[i][2];  // take back xinc
                     itemf[i][2] = 0;                           // stop
                  }

                  x = itemf[i][0];
                  y = itemf[i][1];

                  // moving up
                  if (itemf[i][3] < 0)
                  {
                     if (mSolid.is_up_solid(x, y, 0, 3) == 1)    // only check for solid blocks
                        itemf[i][3] = 0;                 // if collision kill upwards yinc
                     else itemf[i][3] += .1;             // else de-accel
                  }
                  else // not moving up
                  {
                     int a = mSolid.is_down_solid(x, y, 1, 3);             // check for block below
                     if (a==0)
                     {
                        if (! ((type == 99) && (item[i][6] == 2))) // no gravity for exploding bomb
                           itemf[i][3] += .1;                      // apply gravity to yinc

                        if (itemf[i][3] > 3) itemf[i][3] = 3;  // max gravity
                     }
                     if (a) // slow down xinc if block or lift below
                     {
                        // slow down xinc (friction)
                        if (itemf[i][2] > 0)
                        {
                           itemf[i][2] -= .12;                    // slow down +xinc
                           if (itemf[i][2] < 0) itemf[i][2] = 0; // set to zero if crosses zero
                        }

                        if (itemf[i][2] < 0)
                        {
                           itemf[i][2] += .12;                    // slow down -xinc
                           if (itemf[i][2] > 0) itemf[i][2] = 0; // set to zero if crosses zero
                        }
                     }

                     if ((a==1) || (a==2)) // align with ground if block below
                     {
                        itemf[i][1] = (y/20)*20; // align with ground
                        itemf[i][3] = 0;         // zero yinc
                     }

                     if (a > 31) // item riding lift
                     {
                        int capture = 0;

                        if (mLevel.mLift.cur[a-32].yinc < 0) // lift is moving up
                        {
                           int offset = mLevel.mLift.cur[a-32].y - y;   // to prevent lift from picking up early when lift going up
                           if (offset < 21) capture = 1;
                        }
                        if (mLevel.mLift.cur[a-32].yinc >= 0) // lift is moving down or steady
                        {
                           if (mSolid.is_down_solid(x, y, 0, 3)) capture = 0; // to prevent lift attempting to take item down through solid block
                           else capture = 1;
                           int offset = mLevel.mLift.cur[a-32].y - y;   // to prevent lift from picking up early when item going down
                           if (offset > 21) capture = 0;
                        }
                        if (capture)
                        {
                           float lxi = mLevel.mLift.cur[a-32].xinc;
                           float lyi = mLevel.mLift.cur[a-32].yinc;

                           itemf[i][0] += lxi;                           // move x with lift's xinc
                           itemf[i][1] = mLevel.mLift.cur[a-32].y - 20;  // align with lift's y

                           x = itemf[i][0];
                           y = itemf[i][1];

                           if (lyi > 0) // down
                              if (mSolid.is_down_solid(x, y, 0, 3))      // no lift check
                                 itemf[i][1] = (y - (y % 20));           // item not on lift anymore, align with block

                           if (lyi < 0) // up
                              if (mSolid.is_up_solid(x, y, 0, 3) == 1)
                                 itemf[i][1] += 10;

                           if (lxi > 0) // right
                              if (mSolid.is_right_solid(x, y, 1, 3))
                                 itemf[i][0] -= lxi;

                           if (lxi < 0) // left
                              if (mSolid.is_left_solid(x, y, 1, 3))
                                 itemf[i][0] -= lxi;
                        }
                     } // end of riding lift
                  } // end of not moving up
               } // end of not stuck to wall
            } // end of not being carried
         } // end of if moveable
      } // end of iterate all active items
}


int mwItem::is_item_stuck_to_wall(int i)
{
   int x = itemf[i][0];
   int y = itemf[i][1];
   if ( (mSolid.is_left_solid(x,y,0,3)) || (mSolid.is_right_solid(x,y,0,3)) || (mSolid.is_down_solid(x,y,0,3)) || (mSolid.is_up_solid(x,y,0,3)) ) return 1;
   return 0;
}

int mwItem::player_drop_item(int p, int i)
{
   int wall_stuck = 0;
   m_parent.mPlayer.syn[p].carry_item = 0;
   if (item[i][0] != PM_ITEM_TYPE_LIT_BOMB) // not lit bomb
   {
      // check to see if the item is embedded in the wall
      int x = itemf[i][0];
      int y = itemf[i][1];

      if (m_parent.mPlayer.syn[p].left_right) // right
      {
         // is item embedded in a wall to the right?
         while (mSolid.is_right_solid(x, y, 1, 1))
         {
            x--;
            wall_stuck++; // just how stuck was it?
         }
         itemf[i][0] = x;
      }

      if (!m_parent.mPlayer.syn[p].left_right) // left
      {
         // is item embedded in a wall to the left?
         while (mSolid.is_left_solid(x, y, 1, 1))
         {
            x++;
            wall_stuck++; // just how stuck was it?
         }
         itemf[i][0] = x;
       }
   }
   else itemf[i][1] += 2; // when putting bomb in wall, this stops it from snapping to block above
   return wall_stuck;
}




void mwItem::proc_player_carry(int p)
{
   // player is inactive
   if (!m_parent.mPlayer.syn[p].active) return;

   // player is not carrying item
   if (!m_parent.mPlayer.syn[p].carry_item) return;

   // player is paused and not in door travel
   if (m_parent.mPlayer.syn[p].paused && m_parent.mPlayer.syn[p].paused_type != PM_PLAYER_PAUSED_TYPE_DOOR_MOVE) return;


   // get item number and type
   int i = m_parent.mPlayer.syn[p].carry_item-1;
   int type = item[i][0];


   // if player is carrying inactive item, drop item
   if (type == 0)
   {
      m_parent.mPlayer.syn[p].carry_item = 0;
      return;
   }


   // mark player carrying lit bomb or rocket
   if ((type == PM_ITEM_TYPE_LIT_ROCKET) || (type == PM_ITEM_TYPE_LIT_BOMB)) item[i][13] = p;

   // set item position relative to player that's carrying it
   if (type != PM_ITEM_TYPE_LIT_ROCKET)
   {
      itemf[i][1] = m_parent.mPlayer.syn[p].y - 2;
      if (!m_parent.mPlayer.syn[p].left_right) itemf[i][0] = m_parent.mPlayer.syn[p].x - 15;
      if (m_parent.mPlayer.syn[p].left_right)  itemf[i][0] = m_parent.mPlayer.syn[p].x + 15;
   }

   // if player is not holding fire, drop the item
   if (!m_parent.mPlayer.syn[p].fire)
   {
      int wall_stuck = player_drop_item(p, i);

      if (m_parent.mPlayer.syn[p].paused && m_parent.mPlayer.syn[p].paused_type == PM_PLAYER_PAUSED_TYPE_DOOR_MOVE) // dropped item while in door travel
      {
         itemf[i][2] = 0;
         itemf[i][3] = 0;
      }
      else if (wall_stuck < 6)
      {
         if (type != PM_ITEM_TYPE_LIT_ROCKET)            // not lit rocket
         {
            itemf[i][2] = m_parent.mPlayer.syn[p].xinc;  // inherit the players momentum
            itemf[i][3] = m_parent.mPlayer.syn[p].yinc;
            if (m_parent.mPlayer.syn[p].up)    itemf[i][3] -= 6; // throw item upwards
            if (m_parent.mPlayer.syn[p].down)  itemf[i][3] =  3; // throw item downwards
            if (m_parent.mPlayer.syn[p].left)  itemf[i][2] -= 2; // throw item left
            if (m_parent.mPlayer.syn[p].right) itemf[i][2] += 2; // throw item right
         }

         // prevent sticky bombs from sticking to the ground when throwing upwards
         if ((type == PM_ITEM_TYPE_LIT_BOMB) && (item[i][11]) && (m_parent.mPlayer.syn[p].up)) itemf[i][1] -= 2;

      }
   }
}








void mwItem::proc_item_collision(int p, int i)
{
   int type = item[i][0];


   // check if this player is already carrying item
   int already_carrying = 0;
   if (m_parent.mPlayer.syn[p].carry_item) // already carrying item
   {
      already_carrying = 1;

      // any item other than bonus has higher priority
      // if carrying bonus, it will be dropped and new item will be carried

      if ((item[m_parent.mPlayer.syn[p].carry_item][0] == PM_ITEM_TYPE_BONUS) && (type != PM_ITEM_TYPE_BONUS)) // carried item is bonus and new item is not bonus
         already_carrying = 0;
   }

   // check if player can start carrying item
   if ( (!already_carrying) &&     // not carrying item already
         (is_item_carryable(i)) && // item is carryable
         (m_parent.mPlayer.syn[p].fire) )   // fire pressed
   {

      // check to see if this item is already being carried by a player
      bool item_already_carried = 0;
      for (int op=0; op<NUM_PLAYERS; op++)
         if (m_parent.mPlayer.is_player_active_and_not_paused(op) && (m_parent.mPlayer.syn[op].carry_item == i+1)) item_already_carried = 1;

      // allow carry
       if ((!item_already_carried) ||            // item is not already being carried or
          (type == PM_ITEM_TYPE_LIT_ROCKET))     // allow multiple player carry for rocket
          m_parent.mPlayer.syn[p].carry_item = i+1;
   }

   // mark for deno record
   if (m_parent.mPlayer.syn[p].carry_item) mDemoRecord.mark_player_carry(p);


   // proc item collision
   if (type == PM_ITEM_TYPE_DOOR)    proc_door_collision(p, i);
   if (type == PM_ITEM_TYPE_BONUS)   proc_bonus_collision(p, i);
   if (type == PM_ITEM_TYPE_EXIT)    proc_exit_collision(p, i);
   if (type == PM_ITEM_TYPE_KEY)     proc_key_collision(p, i);
   if (type == PM_ITEM_TYPE_START)   proc_start_collision(p, i);
   if (type == PM_ITEM_TYPE_ORB)     proc_orb_collision(p, i);
   if (type == PM_ITEM_TYPE_MINE)    proc_mine_collision(p, i);
   if (type == PM_ITEM_TYPE_BOMB)    proc_bomb_collision(p, i);
   if (type == PM_ITEM_TYPE_MESSAGE) proc_pmsg_collision(i);
   if (type == PM_ITEM_TYPE_ROCKET)  proc_rocket_collision(p, i);
   if (type == PM_ITEM_TYPE_SWITCH)  proc_switch_collision(p, i);
   if (type == PM_ITEM_TYPE_SPRING)  proc_sproingy_collision(p, i);
   if (type == PM_ITEM_TYPE_GATE)    proc_gate_collision(p, i);

}





/*
---------------------------------------------------------------
item[][0] 2 - PM_ITEM_TYPE_BONUS
---------------------------------------------------------------
item[][6] bonus type (0 - Health   1 - Purple Coin)
item[][7] health bonus amount
*/




void mwItem::proc_bonus_collision(int p, int i)
{
   if (item[i][6] == 0) // health bonus
   {
      if (m_parent.mPlayer.syn[p].health < 100)
      {
         item[i][0] = 0;
         m_parent.mPlayer.syn[p].health += item[i][7];
         if (m_parent.mPlayer.syn[p].health > 100) m_parent.mPlayer.syn[p].health = 100;
         mGameEvent.add(PM_GAME_EVENT_BONUS, m_parent.mPlayer.syn[p].x, m_parent.mPlayer.syn[p].y, p, 0, item[i][1], item[i][7]);
      }
   }
   if (item[i][6] == 1) // purple coin
   {
      item[i][0] = 0;
      m_parent.mPlayer.syn[p].stat_purple_coins++;
      mGameEvent.add(PM_GAME_EVENT_COIN, m_parent.mPlayer.syn[p].x, m_parent.mPlayer.syn[p].y, p, 0, 0, 0);
   }
}



/*
---------------------------------------------------------------
-- 7 - PM_ITEM_TYPE_MINE
---------------------------------------------------------------
item[][1] = tile
item[][8] mine damage
*/

void mwItem::proc_mine_collision(int p, int i)
{
   m_parent.mPlayer.syn[p].health -= (float)item[i][8] / 100;
   mGameEvent.add(PM_GAME_EVENT_TALLY_DAMAGE, m_parent.mPlayer.syn[p].x, m_parent.mPlayer.syn[p].y, p, 5, 0, item[i][8]);
}



/*
---------------------------------------------------------------
-- 15 - PM_ITEM_TYPE_SPRING
---------------------------------------------------------------
item[][1] tile
item[][6] jump length (only used in level editor)
item[][7] sproinginess
*/


void mwItem::proc_sproingy_collision(int p, int i)
{
   float px = m_parent.mPlayer.syn[p].x;
   float py = m_parent.mPlayer.syn[p].y;
   float x1 = itemf[i][0] - 10;
   float x2 = itemf[i][0] + 10;
   float y1 = itemf[i][1] - 16;
   float y2 = itemf[i][1] - 8;
   if ( (px > x1) && (px < x2) && (py > y1) && (py < y2) && (m_parent.mPlayer.syn[p].yinc > 0) && (m_parent.mPlayer.syn[p].jump) )  // falling and jump pressed
   {
      m_parent.mPlayer.syn[p].yinc = 0 - (float) item[i][7] / 7.1;
      mGameEvent.add(PM_GAME_EVENT_SPRING, px, py, p, i, 0, 0);
   }
}



float mwItem::get_sproingy_jump_height(int num)
{
   float t1 = item[num][7] / 7.1;
   float t2 = -15; // jump starts not at zero, but at almost one block height off ground

   while (t1 > 0)
   {
      t2 += t1;  // distance moved this time period
      t1 -= 0.2; // minus slow gravity
   }
   return t2;
}

// used for calculating sproinginess from jump height
// used only for map move of sproingy jump height
// misses some numbers
// 1933 = 197
// 1934 = 199
int mwItem::get_sp(float jh)
{
   float t1 = 0;
   float t2 = 0;
   while (t1 < (jh - 15))
   {
      t1 += t2;
      t2 += 0.2;
   }
   return (int) round(t2*7.1);
}





