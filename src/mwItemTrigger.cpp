// mwItemTrigger.cpp

#include "pm.h"
#include "mwLevel.h"
#include "mwBitmap.h"
#include "mwTriggerEvent.h"
#include "mwLoop.h"
#include "mwMiscFnx.h"
#include "mwScreen.h"
#include "mwGameEvent.h"
#include "mwDemoRecord.h"
#include "mwGameState.h"
#include "mwNetgame.h"


/*


---------------------------------------------------------------
-- 6 - PM_ITEM_TYPE_ORB
---------------------------------------------------------------
item[][1] = bitmap

item[][3] = orb flags
#define PM_ITEM_ORB_STATE       0b0000000000000001
#define PM_ITEM_ORB_PREV_STATE  0b0000000000000010
#define PM_ITEM_ORB_TGON        0b0000000000000100
#define PM_ITEM_ORB_TGOF        0b0000000000001000
#define PM_ITEM_ORB_TRIG_TOUCH  0b0000000000010000
#define PM_ITEM_ORB_TRIG_UP     0b0000000000100000
#define PM_ITEM_ORB_TRIG_DOWN   0b0000000001000000
#define PM_ITEM_ORB_TRIG_SHOT   0b0000000010000000
#define PM_ITEM_ORB_TRIG_CURR   0b0000000100000000
#define PM_ITEM_ORB_TRIG_PREV   0b0000001000000000
#define PM_ITEM_ORB_ROTB        0b1100000000000000

item[][6]  = mode
item[][7]  = timer val
item[][8]  = timer count

item[][10] = pm_event STATE ON
item[][11] = pm_event STATE OFF
item[][12] = pm_event TGON
item[][13] = pm_event TGOF

*/

int mwItem::proc_orb_shot_collision(int i)
{
   int s = 8; // collision box size
   float x = itemf[i][0];
   float y = itemf[i][1];
   for (int b=0; b<50; b++)
      if (m_parent.mShot.p[b].active)
      {
         float bx = m_parent.mShot.p[b].x;
         float by = m_parent.mShot.p[b].y;
         if ((x > bx-s) && (x < bx+s) && (y > by-s) && (y < by+s))
         {
            mDemoRecord.mark_player_shot_used(m_parent.mShot.p[b].player, m_parent.mShot.p[b].active, 3);
            return 1;
         }

      }
   return 0;
}


void mwItem::proc_orb(int i)
{
   int MODE = item[i][6];

   // timer mode stuff
   if (MODE == 3) // timed ON
   {
      if (--item[i][8] <= 0)
      {
         item[i][8] = 0;
         item[i][3] &= ~PM_ITEM_ORB_STATE;  // OFF
      }
      else item[i][3] |= PM_ITEM_ORB_STATE; // ON
   }
   if (MODE == 4) // timed OFF
   {
      if (--item[i][8] <= 0)
      {
         item[i][8] = 0;
         item[i][3] |= PM_ITEM_ORB_STATE;    // ON
      }
      else item[i][3] &= ~PM_ITEM_ORB_STATE; // OFF
   }



   if ((item[i][3] & PM_ITEM_ORB_TRIG_SHOT) && (proc_orb_shot_collision(i))) item[i][3] |= PM_ITEM_ORB_TRIG_CURR; // set CURR flag



   // trigger stuff
   if (item[i][3] & PM_ITEM_ORB_TRIG_CURR)                     // currently triggered
   {
      if ((MODE == 3) || (MODE == 4)) item[i][8] = item[i][7]+1; // reset counter
      if (!(item[i][3] & PM_ITEM_ORB_TRIG_PREV))                 // not triggered last time
      {
         item[i][3] |= PM_ITEM_ORB_TRIG_PREV;                  // set PREV flag
         if (MODE == 0) item[i][3] ^= PM_ITEM_ORB_STATE;       // toggle state
         if (MODE == 1) item[i][3] |= PM_ITEM_ORB_STATE;       // stick ON
         if (MODE == 2) item[i][3] &= ~PM_ITEM_ORB_STATE;      // stick OFF
      }
   }
   else item[i][3] &= ~PM_ITEM_ORB_TRIG_PREV;                  // clear PREV flag
   item[i][3] &= ~PM_ITEM_ORB_TRIG_CURR;                       // clear CURR flag



   // STATE stuff
   item[i][3] &= ~PM_ITEM_ORB_TGON;               // clear TGON flag
   item[i][3] &= ~PM_ITEM_ORB_TGOF;               // clear TGOF flag
   if (item[i][3] & PM_ITEM_ORB_STATE)            // orb state ON
   {
      item[i][1] = 419;                           // red orb
      if (!(item[i][3] & PM_ITEM_ORB_PREV_STATE)) // prev OFF
      {
         item[i][3] |= PM_ITEM_ORB_TGON;          // set TGON flag
         item[i][3] |= PM_ITEM_ORB_PREV_STATE;    // set PREV flag
      }
   }
   else                                           // orb state OFF
   {
      item[i][1] = 418;                           // green orb
      if ((item[i][3] & PM_ITEM_ORB_PREV_STATE))  // prev ON
      {
         item[i][3] |=  PM_ITEM_ORB_TGOF;         // set TGOF flag
         item[i][3] &= ~PM_ITEM_ORB_PREV_STATE;   // clear PREV flag
      }
   }

   // clear all events
   mTriggerEvent.event[item[i][10]] = 0;
   mTriggerEvent.event[item[i][11]] = 0;
   mTriggerEvent.event[item[i][12]] = 0;
   mTriggerEvent.event[item[i][13]] = 0;
   int FLAGS = item[i][3];
   if   (FLAGS & PM_ITEM_ORB_STATE)  mTriggerEvent.event[item[i][10]] = 1;
   if (!(FLAGS & PM_ITEM_ORB_STATE)) mTriggerEvent.event[item[i][11]] = 1;
   if   (FLAGS & PM_ITEM_ORB_TGON)   mTriggerEvent.event[item[i][12]] = 1;
   if   (FLAGS & PM_ITEM_ORB_TGOF)   mTriggerEvent.event[item[i][13]] = 1;

}

int mwItem::draw_orb(int i, int x, int y)
{
   item[i][1] = 418;                                      // green orb
   if (item[i][3] & PM_ITEM_ORB_STATE) item[i][1] = 419;  // red orb

   // rotation
   int rb = (item[i][3] & PM_ITEM_ORB_ROTB) >> 14;
   float a=0, xo=0, yo=0; // angle, x and y offsets
   if (rb == 0) { a = 0;             xo = 10, yo = 9; } // floor
   if (rb == 1) { a = ALLEGRO_PI/2;  xo = 7,  yo = 7; } // wall left
   if (rb == 2) { a = ALLEGRO_PI;    xo = 9,  yo = 4; } // ceiling
   if (rb == 3) { a = -ALLEGRO_PI/2; xo = 12, yo = 6; } // wall right

   int MODE = item[i][6];
   int drawn = 0;
   if ((MODE == 3) || (MODE == 4))
   {
      int c1=11, c2=10;
      if (MODE == 4) {c1=10; c2=11;}
      int percent =  ((item[i][8]-1) * 100) / item[i][7];
      if (percent > 0)
      {
         mScreen.draw_percent_barc(x+xo, y+yo, 7, 7,  percent, c1, c2, -1);
         al_draw_rotated_bitmap(mBitmap.sprite[417], 10, 10, x+10, y+10, a, 0);
         drawn = 1;
      }
   }
   if (!drawn) al_draw_rotated_bitmap(mBitmap.sprite[item[i][1]], 10, 10, x+10, y+10, a, 0);
   return 1;
}
void mwItem::proc_orb_collision(int p, int i)
{
   if (  (item[i][3] & PM_ITEM_ORB_TRIG_TOUCH) ||
        ((item[i][3] & PM_ITEM_ORB_TRIG_UP)   && (m_parent.mPlayer.syn[p].up)) ||
        ((item[i][3] & PM_ITEM_ORB_TRIG_DOWN) && (m_parent.mPlayer.syn[p].down)) )
   {
      item[i][3] |= PM_ITEM_ORB_TRIG_CURR;


      // custom final rocket orb
      if ((item[i][12] == 99) && (!mNetgame.ima_client))
      {
         mGameState.level_done_mode = 40;
         mGameState.level_done_player = p;
         mGameState.level_done_frame = mLoop.frame_num;
         mGameState.level_done_next_level = 1;
      }
   }
}


/*
---------------------------------------------------------------
-- 9 - PM_ITEM_TYPE_TRIGGER
---------------------------------------------------------------
item[][3] = trigger flags
#define PM_ITEM_TRIGGER_PLAYER   0b000000000000000000000001
#define PM_ITEM_TRIGGER_ENEMY    0b000000000000000000000010
#define PM_ITEM_TRIGGER_ITEM     0b000000000000000000000100
#define PM_ITEM_TRIGGER_PSHOT    0b000000000000000000001000
#define PM_ITEM_TRIGGER_ESHOT    0b000000000000000000010000
#define PM_ITEM_TRIGGER_CURR     0b000000000000000000100000
#define PM_ITEM_TRIGGER_PREV     0b000000000000000001000000
#define PM_ITEM_TRIGGER_TGON     0b000000000000000010000000
#define PM_ITEM_TRIGGER_TGOF     0b000000000000000100000000
#define PM_ITEM_TRIGGER_LIFT_ON  0b000000000000001000000000
#define PM_ITEM_TRIGGER_LIFT_XC  0b000000000000010000000000
#define PM_ITEM_TRIGGER_LIFT_XF  0b000000000000100000000000
#define PM_ITEM_TRIGGER_LIFT_XL  0b000000000001000000000000
#define PM_ITEM_TRIGGER_LIFT_YC  0b000000000010000000000000
#define PM_ITEM_TRIGGER_LIFT_YF  0b000000000100000000000000
#define PM_ITEM_TRIGGER_LIFT_YL  0b000000001000000000000000
#define PM_ITEM_TRIGGER_DRAW_ON  0b000000010000000000000000
#define PM_ITEM_TRIGGER_COLOR    0b000111100000000000000000

item[][6]  = trigger field x (2000)
item[][7]  = trigger field y (2000)
item[][8]  = trigger field w (2000)
item[][9]  = trigger field x (2000)

item[][10] = trigger field lift number

item[][11] = pm_event CURR ON
item[][12] = pm_event CURR OFF
item[][13] = pm_event TGON
item[][14] = pm_event TGOF

*/

void mwItem::proc_trigger(int i)
{
   int& flags = item[i][3];

   if (flags & PM_ITEM_TRIGGER_LIFT_ON) set_trigger_location_from_lift(i);

   flags &= ~PM_ITEM_TRIGGER_TGON;  // clear toggle ON  trigger flag
   flags &= ~PM_ITEM_TRIGGER_TGOF;  // clear toggle OFF trigger flag
   flags &= ~PM_ITEM_TRIGGER_CURR;  // clear current    trigger flag

   detect_trigger_collisions(i);

   if ( (flags &  PM_ITEM_TRIGGER_CURR)    // is current trigger flag set?
   && (!(flags &  PM_ITEM_TRIGGER_PREV)))  // and previous trigger flag not set?
         flags |= PM_ITEM_TRIGGER_TGON;    // set trigger ON toggle

   if (!(flags &  PM_ITEM_TRIGGER_CURR)    // is current trigger flag not set?
   && ( (flags &  PM_ITEM_TRIGGER_PREV)))  // and previous trigger flag set?
         flags |= PM_ITEM_TRIGGER_TGOF;    // set trigger OFF toggle

   if   (flags &   PM_ITEM_TRIGGER_CURR)    // is current trigger flag set?
         flags |=  PM_ITEM_TRIGGER_PREV;    // set previous trigger flag

   if (!(flags &   PM_ITEM_TRIGGER_CURR))   // is current trigger flag not set?
         flags &= ~PM_ITEM_TRIGGER_PREV;    // clear previous trigger flag

   // clear all events
   mTriggerEvent.event[item[i][11]] = 0;
   mTriggerEvent.event[item[i][12]] = 0;
   mTriggerEvent.event[item[i][13]] = 0;
   mTriggerEvent.event[item[i][14]] = 0;

   if   (flags & PM_ITEM_TRIGGER_CURR)  mTriggerEvent.event[item[i][11]] = 1;
   if (!(flags & PM_ITEM_TRIGGER_CURR)) mTriggerEvent.event[item[i][12]] = 1;
   if   (flags & PM_ITEM_TRIGGER_TGON)  mTriggerEvent.event[item[i][13]] = 1;
   if   (flags & PM_ITEM_TRIGGER_TGOF)  mTriggerEvent.event[item[i][14]] = 1;
}

void mwItem::set_trigger_location_from_lift(int i)
{
   int d = item[i][10]; // lift number
   if (m_parent.mLift.cur[d].active) // only proceed if lift number is valid
   {
      // x axis
      int lx1 = m_parent.mLift.cur[d].x;
      int lx2 = m_parent.mLift.cur[d].x + m_parent.mLift.cur[d].w;
      int C = item[i][3] & PM_ITEM_TRIGGER_LIFT_XC;
      int F = item[i][3] & PM_ITEM_TRIGGER_LIFT_XF;
      int L = item[i][3] & PM_ITEM_TRIGGER_LIFT_XL;
      if (C)
      {
         int lxc = lx1 + (lx2-lx1)/2; // get center of lift
         item[i][6] = lxc - item[i][8]/2;
      }
      else
      {
         if ((!F) && (!L)) item[i][6] = lx1;             // fx1 = lx1
         if ((!F) && ( L)) item[i][6] = lx2;             // fx1 = lx2
         if (( F) && (!L)) item[i][6] = lx1 - item[i][8]; // fx2 = lx1
         if (( F) && ( L)) item[i][6] = lx2 - item[i][8]; // fx2 = lx2
      }
      // y axis
      int ly1 = m_parent.mLift.cur[d].y;
      int ly2 = m_parent.mLift.cur[d].y + m_parent.mLift.cur[d].h;
      C = item[i][3] & PM_ITEM_TRIGGER_LIFT_YC;
      F = item[i][3] & PM_ITEM_TRIGGER_LIFT_YF;
      L = item[i][3] & PM_ITEM_TRIGGER_LIFT_YL;

      if (C)
      {
         int lyc = ly1 + (ly2-ly1)/2; // get center of lift
         item[i][7] = lyc - item[i][9]/2;
      }
      else
      {
         if ((!F) && (!L)) item[i][7] = ly1;             // fy1 = ly1
         if ((!F) && ( L)) item[i][7] = ly2;             // fy1 = ly2
         if (( F) && (!L)) item[i][7] = ly1 - item[i][9]; // fy2 = ly1
         if (( F) && ( L)) item[i][7] = ly2 - item[i][9]; // fy2 = ly2
      }
   }
}


void mwItem::detect_trigger_collisions(int i)
{
   int& flags = item[i][3];

   // trigger field
   int tfx1 = item[i][6]-10;
   int tfy1 = item[i][7]-10;
   int tfx2 = tfx1 + item[i][8];
   int tfy2 = tfy1 + item[i][9];

   if (flags & PM_ITEM_TRIGGER_PLAYER)
      for (int p=0; p<NUM_PLAYERS; p++)
         if (m_parent.mPlayer.is_player_active_and_not_paused(p))
         {
            int x = m_parent.mPlayer.syn[p].x;
            int y = m_parent.mPlayer.syn[p].y;
            if ((x > tfx1) && (x < tfx2) && (y > tfy1) && (y < tfy2)) flags |= PM_ITEM_TRIGGER_CURR;
         }
   if (flags & PM_ITEM_TRIGGER_ENEMY)
      for (int e=0; e<100; e++)
         if (m_parent.mEnemy.Ei[e][0])
         {
            int x = m_parent.mEnemy.Ef[e][0];
            int y = m_parent.mEnemy.Ef[e][1];
            if ((x > tfx1) && (x < tfx2) && (y > tfy1) && (y < tfy2)) flags |= PM_ITEM_TRIGGER_CURR;
         }
   if (flags & PM_ITEM_TRIGGER_ITEM)
      for (int c=0; c<500; c++)
         if (item[c][0])
         {
            int x = itemf[c][0];
            int y = itemf[c][1];
            if ((x > tfx1) && (x < tfx2) && (y > tfy1) && (y < tfy2)) flags |= PM_ITEM_TRIGGER_CURR;
         }
   if (flags & PM_ITEM_TRIGGER_PSHOT) // check player shots
      for (int b=0; b<50; b++)
         if (m_parent.mShot.p[b].active)
         {
            int x = m_parent.mShot.p[b].x;
            int y = m_parent.mShot.p[b].y;
            if ((x > tfx1) && (x < tfx2) && (y > tfy1) && (y < tfy2))
            {
               flags |= PM_ITEM_TRIGGER_CURR;
               mDemoRecord.mark_player_shot_used(m_parent.mShot.p[b].player, m_parent.mShot.p[b].active, 4);
            }
         }
   if (flags & PM_ITEM_TRIGGER_ESHOT) // check enemy shots
      for (int b=0; b<50; b++)
         if (m_parent.mShot.e[b].active)
         {
            int x = m_parent.mShot.e[b].x;
            int y = m_parent.mShot.e[b].y;
            if ((x > tfx1) && (x < tfx2) && (y > tfy1) && (y < tfy2)) flags |= PM_ITEM_TRIGGER_CURR;
         }
}


int mwItem::draw_trigger(int i, int x, int y, int custom)
{
   if (mLoop.level_editor_running)
   {
      al_draw_bitmap(mBitmap.sprite[991], x, y, 0); // draw item shape in level editor, invisible when game running
      if (item[i][3] & PM_ITEM_TRIGGER_LIFT_ON) set_trigger_location_from_lift(i); // snap to lift here because main function won't be called while in level editor
   }

   if ((item[i][3] & PM_ITEM_TRIGGER_DRAW_ON) && (!custom))
   {
      int col = (item[i][3] & PM_ITEM_TRIGGER_COLOR) >> 17;

      float x1 = item[i][6];
      float y1 = item[i][7];
      float x2 = x1 + item[i][8];
      float y2 = y1 + item[i][9];
      mMiscFnx.rectangle_with_diagonal_lines(x1, y1, x2, y2, 10, col, col+96, 0);
   }
   return 1;
}


/*
---------------------------------------------------------------
-- 16 - PM_ITEM_TYPE_ALTERTILES
---------------------------------------------------------------
item[][1] = pm_event_trigger

item[][3] = mode
mode 1 set all to block 1
mode 2 set all block 2 to block 1
mode 3 toggle block 2 to block 1
mode 4 copy area
mode 5 cycle 3
mode 6 cycle 4
mode 7 cycle 4 but don't loop, one way only

item[][6]  = field x (2000)
item[][7]  = field y (2000)
item[][8]  = field w (2000)
item[][9]  = field x (2000)
item[][10] block 1
item[][11] block 2
item[][12] = draw color
item[][13] = copy x or block 3
item[][14] = copy y or block 4
*/




void mwItem::proc_alter_tiles(int i)
{
   int et = item[i][1]; // pm_event trigger we are looking for
   if (mTriggerEvent.event[et])
   {
      int mode = item[i][3];
      int block1 = item[i][10];
      int block2 = item[i][11];
      int block3 = item[i][13]; // shared with copy source
      int block4 = item[i][14]; // shared with copy source

      int x1 = item[i][6]/20;
      int y1 = item[i][7]/20;
      int x2 = x1 + item[i][8]/20;
      int y2 = y1 + item[i][9]/20;

      // copt rect pos
      int x3 = item[i][13]/20;
      int y3 = item[i][14]/20;

      // copt rect offset
      int x4 = x3-x1;
      int y4 = y3-y1;

      for (int x=x1; x<x2; x++)
         for (int y=y1; y<y2; y++)
            if ((x >= 0) && (y >= 0) && (x<100) && (y<100)) // valid level block position
            {
               if (mode == 1) m_parent.change_block(x, y, block1); // set all to block 1
               if (mode == 2) if (m_parent.l[x][y] == block2) m_parent.change_block(x, y, block1); // set all block2 to block 1
               if (mode == 3) // toggle block1 and block 2
               {
                  if      (m_parent.l[x][y] == block1) m_parent.change_block(x, y, block2);
                  else if (m_parent.l[x][y] == block2) m_parent.change_block(x, y, block1);
               }
               if (mode == 4) // copy rect area
               {
                  int sx = x+x4;
                  int sy = y+y4;
                  if ((sx >= 0) && (sy >= 0) && (sx<100) && (sy<100)) m_parent.change_block(x, y, m_parent.l[sx][sy]); // valid level block position
               }

               if (mode == 5) // 3 way cycle
               {
                  if      (m_parent.l[x][y] == block1) mLevel.change_block(x, y, block2);
                  else if (m_parent.l[x][y] == block2) mLevel.change_block(x, y, block3);
                  else if (m_parent.l[x][y] == block3) mLevel.change_block(x, y, block1);
               }

               if (mode == 6) // 4 way cycle
               {
                  if      (m_parent.l[x][y] == block1) m_parent.change_block(x, y, block2);
                  else if (m_parent.l[x][y] == block2) m_parent.change_block(x, y, block3);
                  else if (m_parent.l[x][y] == block3) m_parent.change_block(x, y, block4);
                  else if (m_parent.l[x][y] == block4) m_parent.change_block(x, y, block1);
               }

               if (mode == 7) // 4 way cycle with no loop
               {
                  if      (m_parent.l[x][y] == block1) m_parent.change_block(x, y, block2);
                  else if (m_parent.l[x][y] == block2) m_parent.change_block(x, y, block3);
                  else if (m_parent.l[x][y] == block3) m_parent.change_block(x, y, block4);
               }
         }
   }
}


int mwItem::draw_alter_tiles(int i, int x, int y)
{
   if (mLoop.level_editor_running)
   {
      al_draw_bitmap(mBitmap.sprite[989], x, y, 0); // draw item shape in level editor, invisible when game running
   }
   if (item[i][12]) // draw mode on
   {
      int col = item[i][12];
      float x1 = item[i][6];
      float y1 = item[i][7];
      float x2 = x1 + item[i][8];
      float y2 = y1 + item[i][9];
      mMiscFnx.rectangle_with_diagonal_lines(x1, y1, x2, y2, 10, col, col+96, 0);

      // draw copy area
      if (item[i][3] == 4)
      {
         x1 = item[i][13];
         y1 = item[i][14];
         x2 = x1 + item[i][8];
         y2 = y1 + item[i][9];
         mMiscFnx.rectangle_with_diagonal_lines(x1, y1, x2, y2, 10, col, col+96, 0);
      }
   }
   return 1;
}







/*
---------------------------------------------------------------
-- 17 - PM_ITEM_TYPE_DAMAGE
---------------------------------------------------------------
item[][1]  = event trigger number
item[][3]  = damage flags
#define PM_ITEM_DAMAGE_PLAYER   0b00000000000000001
#define PM_ITEM_DAMAGE_ENEMY    0b00000000000000010
#define PM_ITEM_DAMAGE_ITEM     0b00000000000000100
#define PM_ITEM_DAMAGE_PSHOT    0b00000000000001000
#define PM_ITEM_DAMAGE_ESHOT    0b00000000000010000
#define PM_ITEM_DAMAGE_CURR     0b00000000000100000
#define PM_ITEM_DAMAGE_LIFT_ON  0b00000000001000000
#define PM_ITEM_DAMAGE_LIFT_XC  0b00000000010000000
#define PM_ITEM_DAMAGE_LIFT_XF  0b00000000100000000
#define PM_ITEM_DAMAGE_LIFT_XL  0b00000001000000000
#define PM_ITEM_DAMAGE_LIFT_YC  0b00000010000000000
#define PM_ITEM_DAMAGE_LIFT_YF  0b00000100000000000
#define PM_ITEM_DAMAGE_LIFT_YL  0b00001000000000000

item[][6]  = field x
item[][7]  = field y
item[][8]  = field w
item[][9]  = field h
item[][10] = lift number
item[][11] = mode
item[][12] = player damage
item[][13] = draw type
*/

void mwItem::set_damage_area_location_from_lift(int i)
{
   int d = item[i][10]; // lift number
   if (m_parent.mLift.cur[d].active) // only proceed if lift number is valid
   {
      if (item[i][3] & PM_ITEM_DAMAGE_LIFT_MS) // mirror geometry from lift
      {
         item[i][6] = m_parent.mLift.cur[d].x;
         item[i][7] = m_parent.mLift.cur[d].y;
         item[i][8] = m_parent.mLift.cur[d].w;
         item[i][9] = m_parent.mLift.cur[d].h;
      }
      else
      {
         // x axis
         int lx1 = m_parent.mLift.cur[d].x;
         int lx2 = m_parent.mLift.cur[d].x + m_parent.mLift.cur[d].w;
         int C = item[i][3] & PM_ITEM_DAMAGE_LIFT_XC;
         int F = item[i][3] & PM_ITEM_DAMAGE_LIFT_XF;
         int L = item[i][3] & PM_ITEM_DAMAGE_LIFT_XL;
         if (C)
         {
            int lxc = lx1 + (lx2-lx1)/2; // get center of lift
            item[i][6] = lxc - item[i][8]/2;
         }
         else
         {
            if ((!F) && (!L)) item[i][6] = lx1;              // fx1 = lx1
            if ((!F) && ( L)) item[i][6] = lx2;              // fx1 = lx2
            if (( F) && (!L)) item[i][6] = lx1 - item[i][8]; // fx2 = lx1
            if (( F) && ( L)) item[i][6] = lx2 - item[i][8]; // fx2 = lx2
         }
         // y axis
         int ly1 = m_parent.mLift.cur[d].y;
         int ly2 = m_parent.mLift.cur[d].y + m_parent.mLift.cur[d].h;
         C = item[i][3] & PM_ITEM_DAMAGE_LIFT_YC;
         F = item[i][3] & PM_ITEM_DAMAGE_LIFT_YF;
         L = item[i][3] & PM_ITEM_DAMAGE_LIFT_YL;

         if (C)
         {
            int lyc = ly1 + (ly2-ly1)/2; // get center of lift
            item[i][7] = lyc - item[i][9]/2;
         }
         else
         {
            if ((!F) && (!L)) item[i][7] = ly1;              // fy1 = ly1
            if ((!F) && ( L)) item[i][7] = ly2;              // fy1 = ly2
            if (( F) && (!L)) item[i][7] = ly1 - item[i][9]; // fy2 = ly1
            if (( F) && ( L)) item[i][7] = ly2 - item[i][9]; // fy2 = ly2
         }
      }
   }
}

void mwItem::proc_damage_area_collisions(int i)
{
   int FLAGS = item[i][3];

   if (!(FLAGS & PM_ITEM_DAMAGE_CURR)) return;

   // damage area
   int tfx1 = item[i][6]-10;
   int tfy1 = item[i][7]-10;
   int tfx2 = tfx1 + item[i][8];
   int tfy2 = tfy1 + item[i][9];

   // players
   if (FLAGS & PM_ITEM_DAMAGE_PLAYER)
      for (int p=0; p<NUM_PLAYERS; p++)
         if (m_parent.mPlayer.is_player_active_and_not_paused(p))
         {
            int x = m_parent.mPlayer.syn[p].x;
            int y = m_parent.mPlayer.syn[p].y;
            if ((x > tfx1) && (x < tfx2) && (y > tfy1) && (y < tfy2))
            {
               if (FLAGS & PM_ITEM_DAMAGE_INSTGIB) m_parent.mPlayer.syn[p].health = 0;
               else
               {
                  float ha = (float)item[i][12]/100; // health adjust
                  m_parent.mPlayer.syn[p].health -= ha;
                  if (ha > 0) // lose health
                  {
                     int damage_type = 1; // default
                     if (item[i][2] == 2) damage_type = 2;
                     mGameEvent.add(PM_GAME_EVENT_TALLY_DAMAGE, m_parent.mPlayer.syn[p].x, m_parent.mPlayer.syn[p].y, p, damage_type, 0, item[i][12]); // only do damage event when taking health
                  }
                  else // gain health
                  {
                     if (m_parent.mPlayer.syn[p].health > 100) m_parent.mPlayer.syn[p].health = 100;
                  }
               }
            }
         }
   if (FLAGS & PM_ITEM_DAMAGE_ENEMY)
      for (int e=0; e<100; e++)
         if ((m_parent.mEnemy.Ei[e][0]) && (!m_parent.mEnemy.is_enemy_invincible(e, 3)))
         {
            int x = m_parent.mEnemy.Ef[e][0];
            int y = m_parent.mEnemy.Ef[e][1];
            if ((x > tfx1) && (x < tfx2) && (y > tfy1) && (y < tfy2)) m_parent.mEnemy.Ei[e][31] = 3; // flag that this enemy got hit
         }
   if (FLAGS & PM_ITEM_DAMAGE_ITEM)
      for (int i=0; i<500; i++)
         if (item[i][0])
         {
            int x = itemf[i][0];
            int y = itemf[i][1];
            if ((x > tfx1) && (x < tfx2) && (y > tfy1) && (y < tfy2))
            {
               // kill these immediately
               if ((item[i][0] == PM_ITEM_TYPE_ORB) || (item[i][0] == PM_ITEM_TYPE_TRIGGER) || (item[i][0] == PM_ITEM_TYPE_ALTERTILES) || (item[i][0] == PM_ITEM_TYPE_DAMAGEAREA)) item[i][0] = 0;

               // set time to live to  10
               if ((item[i][0] != PM_ITEM_TYPE_EXPIRING) && (item[i][0] != PM_ITEM_TYPE_START)) item[i][14] = 10;

            }
         }
   if (FLAGS & PM_ITEM_DAMAGE_PSHOT)
      for (int b=0; b<50; b++)
         if (m_parent.mShot.p[b].active)
         {
            int x = m_parent.mShot.p[b].x;
            int y = m_parent.mShot.p[b].y;
            if ((x > tfx1) && (x < tfx2) && (y > tfy1) && (y < tfy2)) m_parent.mShot.p[b].active = 0; // kill the shot
         }
   if (FLAGS & PM_ITEM_DAMAGE_ESHOT)
      for (int b=0; b<50; b++)
         if (m_parent.mShot.e[b].active)
         {
            int x = m_parent.mShot.e[b].x;
            int y = m_parent.mShot.e[b].y;
            if ((x > tfx1) && (x < tfx2) && (y > tfy1) && (y < tfy2)) m_parent.mShot.e[b].active = 0; // kill the shot
         }
}

int mwItem::draw_damage_area(int i, int xt, int yt, int custom)
{
   int FLAGS = item[i][3];
   if (mLoop.level_editor_running)
   {
      al_draw_bitmap(mBitmap.sprite[988], xt, yt, 0);                                 // only draw item shape in level editor, invisible when game running
      if (FLAGS & PM_ITEM_DAMAGE_LIFT_ON) set_damage_area_location_from_lift(i); // set this here only when level editor is running
   }
   // get dimensions of damage field from item int variables
   mwRect<float> f = mwRect<float>::fromX1Y1WH(item[i][6], item[i][7], item[i][8], item[i][9]);

   // if mirroring geometry from lift, get more accurate values (or maybe more current?), then round them
   if ((FLAGS & PM_ITEM_DAMAGE_LIFT_ON) && (FLAGS & PM_ITEM_DAMAGE_LIFT_MS))
   {
      int d = item[i][10]; // lift number
      f.setXYWH(m_parent.mLift.cur[d].x, m_parent.mLift.cur[d].y, m_parent.mLift.cur[d].w, m_parent.mLift.cur[d].h);
      f.round();
   }

   f.set_clipping_rectangle();

   int draw_mode = item[i][13];

   // damage field drawing
   if (!custom)
   {
      if (draw_mode == 1) // rect with diagonal lines
      {
         int col = 11;
         if (FLAGS & PM_ITEM_DAMAGE_CURR) col = 10;
         mMiscFnx.rectangle_with_diagonal_lines(f.x1, f.y1, f.x2, f.y2, 10, col, col+96, 0);
      }


      if ((draw_mode == 3) && (FLAGS & PM_ITEM_DAMAGE_CURR)) // lava
      {
         // alternate animation sequences in the x direction
         int altx = 0;
         for (int hx=f.x1; hx<f.x2; hx+=20)
         {
            int tn = 0;
            if (altx == 0) tn = mBitmap.zz[0][91];
            if (altx == 1) tn = mBitmap.zz[0][93];
            if (altx == 2) tn = mBitmap.zz[0][92];
            if (altx == 3) tn = mBitmap.zz[0][95];
            if (altx == 4) tn = mBitmap.zz[0][94];
            if (++altx > 4) altx = 0;

            // when stacking animation sequences in the y direction, they need to be offset to match
            int alty = 0;
            for (int hy=f.y2; hy>f.y1-20; hy-=20)
            {
               int tny = tn;
               if (alty)
               {
                  tny+=5;
                  if (tny > 18) tny -= 10;
               }
               alty =!alty;
               al_draw_bitmap(mBitmap.sprite[tny], hx, hy, 0);
            }
        }
      }


      if ((draw_mode > 3) && (draw_mode < 11) && (FLAGS & PM_ITEM_DAMAGE_CURR)) // single tile row or column
      {
         int rb = (item[i][3] & PM_ITEM_DAMAGE_ROTB) >> 14;

         int tn = 41 + draw_mode - 4;

         if (rb == 0) // draw only on bottom row
         {
            for (int hx=f.x1; hx<f.x2; hx+=20)
               al_draw_bitmap(mBitmap.sprite[tn], hx, f.y2-20, 0);
         }
         if (rb == 2) // draw only on top row
         {
            for (int hx=f.x1; hx<f.x2; hx+=20)
               al_draw_bitmap(mBitmap.sprite[tn], hx, f.y1, ALLEGRO_FLIP_VERTICAL);
         }

         if (rb == 1) // draw only on left side
         {
            for (int hy=f.y1; hy<f.y2; hy+=20)
               al_draw_rotated_bitmap(mBitmap.sprite[tn], 0, 0, f.x1+20, hy,  ALLEGRO_PI / 2, 0);
         }

         if (rb == 3) // draw only on right side
         {
            for (int hy=f.y1; hy<f.y2; hy+=20)
               al_draw_rotated_bitmap(mBitmap.sprite[tn], 0, 0, f.x2-20, hy+20,  ALLEGRO_PI * 3 / 2, 0);
         }
      }


      if ((draw_mode > 10) && (draw_mode < 16) && (FLAGS & PM_ITEM_DAMAGE_CURR)) // 3 tile columns
      {
         int rb = (item[i][3] & PM_ITEM_DAMAGE_ROTB) >> 14;
         int tn = 19 + draw_mode - 11;

         f.set_clipping_rectangle();

         if (rb == 0) // extend up from bottom
         {
            for (int hx=f.x1; hx<f.x2; hx+=20)
               for (int hy=f.y1; hy<f.y2; hy+=20)
               {
                  if       (hy-f.y1 == 0)   al_draw_bitmap(mBitmap.sprite[tn+ 0], hx, hy, 0); // top
                  else if  (hy-f.y1 <= 20)  al_draw_bitmap(mBitmap.sprite[tn+32], hx, hy, 0); // 2nd top
                  else                      al_draw_bitmap(mBitmap.sprite[tn+64], hx, hy, 0); // everything else
               }
         }
         if (rb == 2) // extend down from top
         {
            for (int hx=f.x1; hx<f.x2; hx+=20)
               for (int hy=f.y2-20; hy>f.y1-20; hy-=20)
               {
                  if       (f.y2-hy == 20)  al_draw_bitmap(mBitmap.sprite[tn+ 0], hx, hy, ALLEGRO_FLIP_VERTICAL); // bottom
                  else if  (f.y2-hy < 40)   al_draw_bitmap(mBitmap.sprite[tn+32], hx, hy, ALLEGRO_FLIP_VERTICAL); // 2nd bottom
                  else                      al_draw_bitmap(mBitmap.sprite[tn+64], hx, hy, ALLEGRO_FLIP_VERTICAL); // everything else
               }
         }
         if (rb == 1) // extend right from left side
         {
            for (int hy=f.y1; hy<f.y2; hy+=20)
               for (int hx=f.x2-20; hx>f.x1-20; hx-=20)
               {
                  if      (f.x2-hx == 20)  al_draw_rotated_bitmap(mBitmap.sprite[tn+ 0], 0, 0, hx+20, hy, ALLEGRO_PI / 2, 0); // right
                  else if (f.x2-hx < 40)   al_draw_rotated_bitmap(mBitmap.sprite[tn+32], 0, 0, hx+20, hy, ALLEGRO_PI / 2, 0); // 2nd right
                  else                     al_draw_rotated_bitmap(mBitmap.sprite[tn+64], 0, 0, hx+20, hy, ALLEGRO_PI / 2, 0); // everything else
               }
         }
         if (rb == 3) // extend left from right side
         {
            for (int hy=f.y1; hy<f.y2; hy+=20)
               for (int hx=f.x1; hx<f.x2; hx+=20)
               {
                  if       (hx-f.x1 == 0)  al_draw_rotated_bitmap(mBitmap.sprite[tn+ 0], 0, 0, hx, hy+20, ALLEGRO_PI * 3/2, 0); // left
                  else if  (hx-f.x1 <=20)  al_draw_rotated_bitmap(mBitmap.sprite[tn+32], 0, 0, hx, hy+20, ALLEGRO_PI * 3/2, 0); // 2nd left
                  else                     al_draw_rotated_bitmap(mBitmap.sprite[tn+64], 0, 0, hx, hy+20, ALLEGRO_PI * 3/2, 0); // everything else
               }
         }
      }

      if ((draw_mode > 15) && (draw_mode < 21) && (FLAGS & PM_ITEM_DAMAGE_CURR)) // 3 tile columns - double ended
      {
         int rb = (item[i][3] & PM_ITEM_DAMAGE_ROTB) >> 14;
         int tn = 19 + draw_mode - 16;

         f.set_clipping_rectangle();

         if ((rb == 0) || (rb == 2)) // vertical
         {
            mwRect<float> uh = mwRect<float>::fromX1Y1WH(f.x1, f.y1,       f.w, f.h/2); // upper half
            mwRect<float> lh = mwRect<float>::fromX1Y1WH(f.x1, f.y1+f.h/2, f.w, f.h/2); // lower half


            uh.set_clipping_rectangle();
            for (int hx=f.x1; hx<f.x2; hx+=20)
               for (int hy=uh.y1; hy<uh.y2; hy+=20)
               {
                  if       (hy-uh.y1 == 0)   al_draw_bitmap(mBitmap.sprite[tn+ 0], hx, hy, 0); // top
                  else if  (hy-uh.y1 <= 20)  al_draw_bitmap(mBitmap.sprite[tn+32], hx, hy, 0); // 2nd top
                  else                       al_draw_bitmap(mBitmap.sprite[tn+64], hx, hy, 0); // everything else
               }
            lh.set_clipping_rectangle();
            for (int hx=f.x1; hx<f.x2; hx+=20)
               for (int hy=lh.y2-20; hy>lh.y1-20; hy-=20)
               {
                  if       (lh.y2-hy == 20)  al_draw_bitmap(mBitmap.sprite[tn+ 0], hx, hy, ALLEGRO_FLIP_VERTICAL); // bottom
                  else if  (lh.y2-hy <= 40)  al_draw_bitmap(mBitmap.sprite[tn+32], hx, hy, ALLEGRO_FLIP_VERTICAL); // 2nd bottom
                  else                       al_draw_bitmap(mBitmap.sprite[tn+64], hx, hy, ALLEGRO_FLIP_VERTICAL); // everything else
               }
         }


         if ((rb == 1) || (rb == 3)) // horizontal
         {
            mwRect<float> lh = mwRect<float>::fromX1Y1WH(f.x1,         f.y1, f.w/2, f.h); // left half
            mwRect<float> rh = mwRect<float>::fromX1Y1WH(f.x1 + f.w/2, f.y1, f.w/2, f.h); // right half

            for (int hy=f.y1; hy<f.y2; hy+=20)
               for (int hx=lh.x1; hx<lh.x2; hx+=20)
               {
                  if       (hx-lh.x1 ==  0)  al_draw_rotated_bitmap(mBitmap.sprite[tn+ 0], 0, 0, hx+20, hy, ALLEGRO_PI / 2, ALLEGRO_FLIP_VERTICAL); // left
                  else if  (hx-lh.x1 <= 20)  al_draw_rotated_bitmap(mBitmap.sprite[tn+32], 0, 0, hx+20, hy, ALLEGRO_PI / 2, ALLEGRO_FLIP_VERTICAL); // 2nd left
                  else                       al_draw_rotated_bitmap(mBitmap.sprite[tn+64], 0, 0, hx+20, hy, ALLEGRO_PI / 2, ALLEGRO_FLIP_VERTICAL); // everything else
               }

            for (int hy=f.y1; hy<f.y2; hy+=20)
               for (int hx=rh.x2-20; hx>rh.x1-20; hx-=20)
               {
                  if      (rh.x2-hx == 20)  al_draw_rotated_bitmap(mBitmap.sprite[tn+ 0], 0, 0, hx+20, hy, ALLEGRO_PI / 2, 0); // right
                  else if (rh.x2-hx <= 40)  al_draw_rotated_bitmap(mBitmap.sprite[tn+32], 0, 0, hx+20, hy, ALLEGRO_PI / 2, 0); // 2nd right
                  else                      al_draw_rotated_bitmap(mBitmap.sprite[tn+64], 0, 0, hx+20, hy, ALLEGRO_PI / 2, 0); // everything else
               }

         }
      }


      if (draw_mode == 2) // spikey floor
      {
         int tn = 804; // off by default
         if (item[i][11] == 2) // mode on unless triggered
         {
            tn = 806; // 2/3 on by default
            if (mTriggerEvent.event[item[i][1]]) // event currently triggered (damage off)
            {
               float rtio = get_timer_ratio_for_event(item[i][1]);
               if ((rtio >= 0.0) && (rtio < 0.33)) tn = 804;
               if ((rtio > 0.33) && (rtio < 0.66)) tn = 805;
               if ((rtio > 0.66) && (rtio < 1.00)) tn = 806;
            }
         }
         if (item[i][11] == 3) // mode off unless triggered
         {
            tn = 806; // 2/3 on by default
            if (!mTriggerEvent.event[item[i][1]]) // event currently not triggered (damage off)
            {
               float rtio = get_timer_ratio_for_event(item[i][1]);
               if ((rtio >= 0.0) && (rtio < 0.33)) tn = 804;
               if ((rtio > 0.33) && (rtio < 0.66)) tn = 805;
               if ((rtio > 0.66) && (rtio < 1.00)) tn = 806;
            }
         }

         if (FLAGS & PM_ITEM_DAMAGE_CURR) tn = 807;

         //printf("f:%d rtio:%f tn:%d\n", mLoop.frame_num, rtio, tn);

         for (int hx=f.x1; hx<f.x2; hx+=20)
            al_draw_bitmap(mBitmap.sprite[tn], hx, f.y2-20, 0); // draw spikes only on bottom row
      }
   }
   al_reset_clipping_rectangle();
   return 1;
}

void mwItem::proc_damage_area(int i)
{
   int& flags = item[i][3];

   int et = item[i][1];                 // number of pm_event trigger we are looking for
   int trig = mTriggerEvent.event[et];  // is the trigger event set?
   if (et == 0) trig = 0;               // if event is zero, ignore

   if (flags & PM_ITEM_DAMAGE_LIFT_ON) set_damage_area_location_from_lift(i); // follow lift location

   proc_damage_area_collisions(i);

   int mode = item[i][11];
   if (mode == 0) flags |= PM_ITEM_DAMAGE_CURR;             // current damage always set
   if ((mode == 1) && (trig)) flags ^= PM_ITEM_DAMAGE_CURR; // toggle current damage flag
   if (mode == 2) // damage on unless triggered
   {
      if (trig) flags &= ~PM_ITEM_DAMAGE_CURR; // damage off
      else      flags |=  PM_ITEM_DAMAGE_CURR; // damage on
   }
   if (mode == 3) // damage off unless triggered
   {
      if (trig) flags |=  PM_ITEM_DAMAGE_CURR; // damage on
      else      flags &= ~PM_ITEM_DAMAGE_CURR; // damage off
   }
}



/*
---------------------------------------------------------------
-- 13 - PM_ITEM_TYPE_TIMER
---------------------------------------------------------------
item[][3]  = flags
#define PM_ITEM_TIMER_COUNT         0b11111111111111110000000000000000
#define PM_ITEM_TIMER_T1_MODE       0b00000000000000001110000000000000
#define PM_ITEM_TIMER_T2_MODE       0b00000000000000000001110000000000
#define PM_ITEM_TIMER_T1_OP_MODE    0b00000000000000000000001000000000
#define PM_ITEM_TIMER_T2_OP_MODE    0b00000000000000000000000100000000
#define PM_ITEM_TIMER_DRAW_MODE     0b00000000000000000000000000000010
#define PM_ITEM_TIMER_STATE_CURR    0b00000000000000000000000000000001

item[][6]  = display x
item[][7]  = display y
item[][8]  = display w
item[][9]  = display h

item[][10] = t1 reset val
item[][11] = t2 reset val
item[][12] = t1 i/p event
item[][13] = t1 o/p event
item[][14] = t2 i/p event
item[][15] = t2 o/p event

*/


int mwItem::draw_timer(int i, int x, int y, int custom)
{
   int state, t1, t2, t1om, t2om, time, draw_mode;
   get_timer_flags(item[i][3], state, t1, t2, t1om, t2om, time, draw_mode);

   float x1 = item[i][6];
   float y1 = item[i][7];
   float w =  item[i][8];
   float h =  item[i][9];
   float x2 = x1 + w;
   float y2 = y1 + h;

   if (mLoop.level_editor_running)
   {
      al_draw_bitmap(mBitmap.sprite[987], x, y, 0); // draw item shape in level editor, invisible when game running
   }
   if ((!custom) && (draw_mode))
   {
      int percent = 0;
      if (state == 1)
      {
         int lt = item[i][10]; // total time
         int dt = time;        // current time
         if (lt > 0)           // prevent divide by zero
         {
            percent = 100 - (dt * 100) / lt;
         }
      }
      if (state == 2)
      {
         int lt = item[i][11]; // total time
         int dt = time;        // current time
         if (lt > 0)           // prevent divide by zero
         {
            percent = (dt * 100) / lt;
         }
      }

      int z = 2;
      mScreen.draw_percent_barf(x1+z, y1+z, x2-z, y2-z, percent);
      //al_draw_textf(mFont.pr8, mColor.pc[15], x+10, y-10, ALLEGRO_ALIGN_CENTER, "st:%d  [%d]", state, time/10);
   }
   return 1;
}

void mwItem::proc_timer(int i)
{
   int state = 0;
   int t1_mode = 0;
   int t2_mode = 0;
   int t1_op_mode = 0;
   int t2_op_mode = 0;
   int cnt = 0;
   int draw_mode = 0;

   get_timer_flags(item[i][3], state, t1_mode, t2_mode, t1_op_mode, t2_op_mode, cnt, draw_mode);

   // clear output events
   mTriggerEvent.event[item[i][13]] = 0;
   mTriggerEvent.event[item[i][15]] = 0;

   if (state == 1)
   {
      if (t1_op_mode) mTriggerEvent.event[item[i][13]] = 1; // emit timer 1 event continuously
      // check to see if we should run down the timer
      switch (t1_mode)
      {
         case 0: // free run
            cnt--;
         break;
         case 1: // free run after trigger
            if (cnt < item[i][10]) cnt--;                      // already triggered
            else if (mTriggerEvent.event[item[i][12]]) cnt--;  // look for event to start
         break;
         case 2: // run while trigger
            if (mTriggerEvent.event[item[i][12]]) cnt--;
         break;
         case 3: // run while trigger, reset if not
            if (mTriggerEvent.event[item[i][12]]) cnt--;
            else cnt = item[i][10]; // reset timer
         break;
         case 4: // reset if triggered, run while not triggered
            if (mTriggerEvent.event[item[i][12]]) cnt = item[i][10];
            else cnt--;
         break;
      }
      if (cnt > item[i][10]) cnt = item[i][10]; // in case the current value of the timer is greater than the set point
      if (cnt <= 0)
      {
         state = 2;                            // set state 2
         cnt = item[i][11];                    // reset with timer 2
         mTriggerEvent.event[item[i][13]] = 1; // emit timer 1 end event
      }
   }
   if (state == 2)
   {
      if (t2_op_mode) mTriggerEvent.event[item[i][15]] = 1; // emit timer 2 event continuosly
      // check to see if we should run down the timer
      switch (t2_mode)
      {
         case 0: // free run
            cnt--;
         break;
         case 1: // free run after trigger
            if (cnt < item[i][11]) cnt--;               // already triggered
            else if (mTriggerEvent.event[item[i][14]]) cnt--;  // look for event to start
         break;
         case 2: // run while trigger
            if (mTriggerEvent.event[item[i][14]]) cnt--;
         break;
         case 3: // run while trigger, reset if not
            if (mTriggerEvent.event[item[i][14]]) cnt--;
            else cnt = item[i][11]; // reset timer
         break;
         case 4: // reset if triggered, run while not triggered
            if (mTriggerEvent.event[item[i][14]]) cnt = item[i][11];
            else cnt--;
         break;
      }
      if (cnt > item[i][11]) cnt = item[i][11]; // in case the current value of the timer is greater than the set point
      if (cnt <= 0)
      {
         state = 1;                            // set state 1
         cnt = item[i][10];                    // reset with timer 1
         mTriggerEvent.event[item[i][15]] = 1; // emit timer 2 end event
      }
   }
   set_timer_flags(item[i][3], state, t1_mode, t2_mode, t1_op_mode, t2_op_mode, cnt, draw_mode);
}

void mwItem::set_timer_flags(int &pack, int state, int t1_mode, int t2_mode, int t1_op_mode, int t2_op_mode, int cnt, int draw_mode)
{
   pack = state -1;

   if (draw_mode) pack += 0b00010;

   int H16 = cnt << 16;                       // shift to upper 16 bits
   H16 &= 0b11111111111111110000000000000000; // clear other bits
   pack += H16;
   int t1m = t1_mode << 13;                   // shift to bits 13, 14 and 15
   t1m &= 0b00000000000000001110000000000000; // clear other bits
   pack += t1m;
   int t2m = t2_mode << 10;                   // shift to bits 10, 11 and 12
   t2m &= 0b00000000000000000001110000000000; // clear other bits
   pack += t2m;

   int t1om = t1_op_mode << 9;                 // shift to bit 9
   t1om &= 0b00000000000000000000001000000000; // clear other bits
   pack += t1om;

   int t2om = t2_op_mode << 8;                 // shift to bit 8
   t2om &= 0b00000000000000000000000100000000; // clear other bits
   pack += t2om;


}

void mwItem::get_timer_flags(int pack, int &state, int &t1_mode, int &t2_mode, int &t1_op_mode, int &t2_op_mode, int &cnt, int &draw_mode)
{
   cnt = pack >> 16;

   t1_mode = pack >> 13;
   t1_mode           &= 0b00000000000000000000000000000111;  // clear other bits

   t2_mode = pack >> 10;
   t2_mode           &= 0b00000000000000000000000000000111;  // clear other bits

   t1_op_mode = pack >> 9;
   t1_op_mode        &= 0b00000000000000000000000000000001;

   t2_op_mode = pack >> 8;
   t2_op_mode        &= 0b00000000000000000000000000000001;

   draw_mode = 0;
   if (pack & 0b00000000000000000000000000000010) draw_mode = 1;

   state = 1 + (pack &  0b00000000000000000000000000000001);
}

float mwItem::get_timer_ratio_for_event(int ev)
{
   int ti = -1;
   for (int i=0; i<500; i++)
      if (item[i][0] == 13) // timer
      {
         if (item[i][13] == ev) {ti = i; i=500; }
         if (item[i][15] == ev) {ti = i; i=500; }
      }
   if (ti > -1)
   {
      int state, t1, t2, t1om, t2om, cnt, draw_mode;
      get_timer_flags(item[ti][3], state, t1, t2, t1om, t2om, cnt, draw_mode);
      float tot;
      if (state == 1) tot = item[ti][10];
      if (state == 2) tot = item[ti][11];
      if (tot != 0) return 1 - (float)cnt / tot;
   }
   return 0;
}
