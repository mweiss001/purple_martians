// mwTriggerEvent.cpp

#include "pm.h"
#include "mwTriggerEvent.h"
#include "mwFont.h"
#include "mwColor.h"
#include "mwDisplay.h"
#include "mwInput.h"
#include "mwEventQueue.h"
#include "mwLevel.h"
#include "mwLevelEditor.h"
#include "mwWindowManager.h"
#include "mwScreen.h"
#include "mwMiscFnx.h"
#include "mwLoop.h"



mwTriggerEvent mTriggerEvent;


mwTriggerEvent::mwTriggerEvent()
{
   initialize();
}

void mwTriggerEvent::initialize()
{
   for (int x=0; x<1000; x++) event[x] = 0;
}


void mwTriggerEvent::show_event_line(int x, int &y, int ev, int type, int v1, int v2)
{
   if (type == PM_OBJECT_TYPE_ITEM)
   {
      if (mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_START)      al_draw_textf(mFont.pr8, mColor.pc[5],  x, y, 0, "ev:%2d - item:%3d [str] ", ev, v1);
      if (mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_ORB)        al_draw_textf(mFont.pr8, mColor.pc[7],  x, y, 0, "ev:%2d - item:%3d [orb] ", ev, v1);
      if (mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_TRIGGER)    al_draw_textf(mFont.pr8, mColor.pc[14], x, y, 0, "ev:%2d - item:%3d [trg] ", ev, v1);
      if (mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_MESSAGE)    al_draw_textf(mFont.pr8, mColor.pc[11], x, y, 0, "ev:%2d - item:%3d [msg] ", ev, v1);
      if (mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_ALTERTILES) al_draw_textf(mFont.pr8, mColor.pc[13], x, y, 0, "ev:%2d - item:%3d [alt] ", ev, v1);
      if (mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_DAMAGEAREA) al_draw_textf(mFont.pr8, mColor.pc[10], x, y, 0, "ev:%2d - item:%3d [dmg] ", ev, v1);
      if (mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_HIDER)      al_draw_textf(mFont.pr8, mColor.pc[10], x, y, 0, "ev:%2d - item:%3d [hdr] ", ev, v1);

      if ((mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_TIMER) && (v2 == 1)) al_draw_textf(mFont.pr8, mColor.pc[10], x, y, 0, "ev:%2d - item:%3d [t1 i/p]  ", ev, v1);
      if ((mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_TIMER) && (v2 == 2)) al_draw_textf(mFont.pr8, mColor.pc[10], x, y, 0, "ev:%2d - item:%3d [t1 o/p]  ", ev, v1);
      if ((mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_TIMER) && (v2 == 3)) al_draw_textf(mFont.pr8, mColor.pc[10], x, y, 0, "ev:%2d - item:%3d [t2 i/p]  ", ev, v1);
      if ((mLevel.mItem.item[v1][0] == PM_ITEM_TYPE_TIMER) && (v2 == 4)) al_draw_textf(mFont.pr8, mColor.pc[10], x, y, 0, "ev:%2d - item:%3d [t2 o/p]  ", ev, v1);
   }
   if (type == PM_OBJECT_TYPE_ENEMY)
   {
      if (mLevel.mEnemy.Ei[v1][0] == PM_ENEMY_TYPE_CLONER)                 al_draw_textf(mFont.pr8, mColor.pc[7],  x, y, 0, "ev:%2d - enem:%3d [cloner] ", ev, v1);
      if ((mLevel.mEnemy.Ei[v1][0] == PM_ENEMY_TYPE_VINEPOD) && (v2 == 0)) al_draw_textf(mFont.pr8, mColor.pc[7],  x, y, 0, "ev:%2d - enem:%3d [vp i/p] ", ev, v1);
      if ((mLevel.mEnemy.Ei[v1][0] == PM_ENEMY_TYPE_VINEPOD) && (v2 == 1)) al_draw_textf(mFont.pr8, mColor.pc[7],  x, y, 0, "ev:%2d - enem:%3d [vp o/p] ", ev, v1);
   }

   if (type == PM_OBJECT_TYPE_LIFT)
   {
      al_draw_textf(mFont.pr8, mColor.pc[15], x, y, 0, "ev:%2d - lift:%3d step:%d", ev, v1, v2);
   }
   y+=8;
}


void mwTriggerEvent::show_all_events()
{
   int x = 0, y = 20;
   al_set_target_backbuffer(mDisplay.display);
   al_clear_to_color(al_map_rgb(0,0,0));

   al_draw_textf(mFont.pr8, mColor.pc[15], 0, 0, 0, "All non-zero event references");

   // iterate items
   for (int i=0; i<500; i++)
   {
      int type = mLevel.mItem.item[i][0];
      if (type == PM_ITEM_TYPE_ORB)
      {
         if (mLevel.mItem.item[i][10]) show_event_line(x, y, mLevel.mItem.item[i][10], PM_OBJECT_TYPE_ITEM, i, 0);
         if (mLevel.mItem.item[i][11]) show_event_line(x, y, mLevel.mItem.item[i][11], PM_OBJECT_TYPE_ITEM, i, 0);
         if (mLevel.mItem.item[i][12]) show_event_line(x, y, mLevel.mItem.item[i][12], PM_OBJECT_TYPE_ITEM, i, 0);
         if (mLevel.mItem.item[i][13]) show_event_line(x, y, mLevel.mItem.item[i][13], PM_OBJECT_TYPE_ITEM, i, 0);
      }
      if (type == PM_ITEM_TYPE_TRIGGER)
      {
         if (mLevel.mItem.item[i][11]) show_event_line(x, y, mLevel.mItem.item[i][11], PM_OBJECT_TYPE_ITEM, i, 0);
         if (mLevel.mItem.item[i][12]) show_event_line(x, y, mLevel.mItem.item[i][12], PM_OBJECT_TYPE_ITEM, i, 0);
         if (mLevel.mItem.item[i][13]) show_event_line(x, y, mLevel.mItem.item[i][13], PM_OBJECT_TYPE_ITEM, i, 0);
         if (mLevel.mItem.item[i][14]) show_event_line(x, y, mLevel.mItem.item[i][14], PM_OBJECT_TYPE_ITEM, i, 0);
      }
      if (type == PM_ITEM_TYPE_TIMER)
      {
         if (mLevel.mItem.item[i][12]) show_event_line(x, y, mLevel.mItem.item[i][12], PM_OBJECT_TYPE_ITEM, i, 1); // t1 i/p
         if (mLevel.mItem.item[i][13]) show_event_line(x, y, mLevel.mItem.item[i][13], PM_OBJECT_TYPE_ITEM, i, 2); // t1 o/p
         if (mLevel.mItem.item[i][14]) show_event_line(x, y, mLevel.mItem.item[i][14], PM_OBJECT_TYPE_ITEM, i, 3); // t2 i/p
         if (mLevel.mItem.item[i][15]) show_event_line(x, y, mLevel.mItem.item[i][15], PM_OBJECT_TYPE_ITEM, i, 4); // t2 o/p

      }
      if ((type == PM_ITEM_TYPE_START )     && (mLevel.mItem.item[i][9])) show_event_line(x, y, mLevel.mItem.item[i][9], PM_OBJECT_TYPE_ITEM, i, 0);
      if ((type == PM_ITEM_TYPE_MESSAGE)    && (mLevel.mItem.item[i][1])) show_event_line(x, y, mLevel.mItem.item[i][1], PM_OBJECT_TYPE_ITEM, i, 0);
      if ((type == PM_ITEM_TYPE_ALTERTILES) && (mLevel.mItem.item[i][1])) show_event_line(x, y, mLevel.mItem.item[i][1], PM_OBJECT_TYPE_ITEM, i, 0);
      if ((type == PM_ITEM_TYPE_DAMAGEAREA) && (mLevel.mItem.item[i][1])) show_event_line(x, y, mLevel.mItem.item[i][1], PM_OBJECT_TYPE_ITEM, i, 0);
      if ((type == PM_ITEM_TYPE_HIDER)      && (mLevel.mItem.item[i][1])) show_event_line(x, y, mLevel.mItem.item[i][1], PM_OBJECT_TYPE_ITEM, i, 0);
   }

   // iterate enemies
   for (int e=0; e<100; e++)
   {
      if (mLevel.mEnemy.Ei[e][0] == PM_ENEMY_TYPE_CLONER)
         if (mLevel.mEnemy.Ei[e][8]) show_event_line(x, y, mLevel.mEnemy.Ei[e][8], PM_OBJECT_TYPE_ENEMY, e, 0);

      if (mLevel.mEnemy.Ei[e][0] == PM_ENEMY_TYPE_VINEPOD)
      {
         if (mLevel.mEnemy.Ei[e][18]) show_event_line(x, y, mLevel.mEnemy.Ei[e][18], PM_OBJECT_TYPE_ENEMY, e, 0);
         if (mLevel.mEnemy.Ei[e][19]) show_event_line(x, y, mLevel.mEnemy.Ei[e][19], PM_OBJECT_TYPE_ENEMY, e, 1);
      }
   }

   // iterate lifts
   for (int l=0; l<NUM_LIFTS; l++)
      if (mLevel.mLift.cur[l].active)
         // iterate steps
            for (int s=0; s<mLevel.mLift.cur[l].num_steps; s++)
            {
               int type = mLevel.mLift.stp[l][s].type;
               int val = mLevel.mLift.stp[l][s].val;
               if ((val) && ((type == PM_LIFT_STEP_TYPE_WAIT_EVENT) || (type == PM_LIFT_STEP_TYPE_SEND_EVENT)))  show_event_line(x, y, val, PM_OBJECT_TYPE_LIFT, l, s);
            }




   al_flip_display();
   mInput.tsw(); // wait for keypress
}


// check the clt list for an existing translation from a source event
// return the destination translation used or 0 if no translation
int mwTriggerEvent::check_clt_for_source_event(int ev, int clt[][5], int clt_last)
{
   for (int i=0; i<clt_last; i++)
      if (clt[i][3] == ev) return clt[i][4];
   return 0;
}

int mwTriggerEvent::add_item_link_translation(int obt, int num, int ext, int src_ev, int clt[][5], int clt_last)
{
   if (src_ev) // do nothing for event zero
   {
      // check if this event already has a translation and get it if it does
      int dst_ev = check_clt_for_source_event(src_ev, clt, clt_last);
      if (!dst_ev) dst_ev = get_unused_pm_event_extended(clt, clt_last); // no existing translation found
      clt[clt_last][0] = obt;    // object type
      clt[clt_last][1] = num;    // item # in selection
      clt[clt_last][2] = ext;    // item var #
      clt[clt_last][3] = src_ev;
      clt[clt_last][4] = dst_ev;
      return 1;
   }
   return 0; // nothing added
}


// checks all objects for a reference to the passed event number
int mwTriggerEvent::is_pm_event_used(int ev)
{
   // iterate items
   for (int i=0; i<500; i++)
   {
      if (mLevel.mItem.item[i][0] == PM_ITEM_TYPE_ORB)
      {
         if (mLevel.mItem.item[i][10] == ev) return 1;
         if (mLevel.mItem.item[i][11] == ev) return 1;
         if (mLevel.mItem.item[i][12] == ev) return 1;
         if (mLevel.mItem.item[i][13] == ev) return 1;
      }
      if (mLevel.mItem.item[i][0] == PM_ITEM_TYPE_TRIGGER)
      {
         if (mLevel.mItem.item[i][11] == ev) return 1;
         if (mLevel.mItem.item[i][12] == ev) return 1;
         if (mLevel.mItem.item[i][13] == ev) return 1;
         if (mLevel.mItem.item[i][14] == ev) return 1;
      }
      if (mLevel.mItem.item[i][0] == PM_ITEM_TYPE_TIMER)
      {
         if (mLevel.mItem.item[i][12] == ev) return 1;
         if (mLevel.mItem.item[i][13] == ev) return 1;
         if (mLevel.mItem.item[i][14] == ev) return 1;
         if (mLevel.mItem.item[i][15] == ev) return 1;
      }
      if ((mLevel.mItem.item[i][0] == PM_ITEM_TYPE_START )     && (mLevel.mItem.item[i][9] == ev)) return 1;
      if ((mLevel.mItem.item[i][0] == PM_ITEM_TYPE_MESSAGE)    && (mLevel.mItem.item[i][1] == ev)) return 1;
      if ((mLevel.mItem.item[i][0] == PM_ITEM_TYPE_ALTERTILES) && (mLevel.mItem.item[i][1] == ev)) return 1;
      if ((mLevel.mItem.item[i][0] == PM_ITEM_TYPE_DAMAGEAREA) && (mLevel.mItem.item[i][1] == ev)) return 1;
      if ((mLevel.mItem.item[i][0] == PM_ITEM_TYPE_HIDER)      && (mLevel.mItem.item[i][1] == ev)) return 1;
   }


   // iterate enemies
   for (int e=0; e<100; e++)
   {
      if ((mLevel.mEnemy.Ei[e][0] == PM_ENEMY_TYPE_CLONER) &&  (mLevel.mEnemy.Ei[e][8] == ev)) return 1;
      if ((mLevel.mEnemy.Ei[e][0] == PM_ENEMY_TYPE_VINEPOD) && ((mLevel.mEnemy.Ei[e][18] == ev) || (mLevel.mEnemy.Ei[e][19] == ev))) return 1;
   }
   // iterate lifts
   for (int l=0; l<NUM_LIFTS; l++)
      if (mLevel.mLift.cur[l].active)
         for (int s=0; s<mLevel.mLift.cur[l].num_steps; s++) // iterate steps
            if ( ( (mLevel.mLift.stp[l][s].type == PM_LIFT_STEP_TYPE_WAIT_EVENT) || (mLevel.mLift.stp[l][s].type == PM_LIFT_STEP_TYPE_SEND_EVENT)) && (mLevel.mLift.stp[l][s].val == ev)) return 1;



   return 0;
}

// checks objects and translation table
int mwTriggerEvent::get_unused_pm_event_extended(int clt[][5], int clt_last)
{
   int ev = 1; // starting event to test (don't ever use event 0)
   int done = 0;

   while (!done)
   {
      int used = 0;

      if (is_pm_event_used(ev)) used = 1; // first check all object that use events

      for (int i=0; i<clt_last; i++) // then also check the translation table
         if ((clt[i][3] == ev) || (clt[i][4] == ev)) used = 1;

      if (used == 0) return ev; // found one!
      else if (++ev > 999) done = 1;
   }
   return 0; // only if no unused can be found
}

// only checks objects
int mwTriggerEvent::get_unused_pm_event()
{
   int ev = 1; // don't ever use event 0
   int done = 0;
   while (!done)
   {
      if (!is_pm_event_used(ev)) return ev;
      else if (++ev > 999) done = 1;
   }
   return 0; // only if no unused event can be found
}



void mwTriggerEvent::find_event_txrs_for_event(int ev, int &evan, int eva[][2])
/*
   finds all event transmitters that match ev
   fills array eva with x and x positions
*/
{
   // iterate items
   for (int i=0; i<500; i++)
   {
      int type = mLevel.mItem.item[i][0];
      bool match = false;
      if ((type == PM_ITEM_TYPE_TRIGGER) && ((mLevel.mItem.item[i][11] == ev) || (mLevel.mItem.item[i][12] == ev) || (mLevel.mItem.item[i][13] == ev) || (mLevel.mItem.item[i][14] == ev))) match = true;
      if ((type == PM_ITEM_TYPE_ORB) && ((mLevel.mItem.item[i][10] == ev) || (mLevel.mItem.item[i][11] == ev) || (mLevel.mItem.item[i][12] == ev) || (mLevel.mItem.item[i][13] == ev))) match = true;
      if ((type == PM_ITEM_TYPE_TIMER) && ((mLevel.mItem.item[i][13] == ev) || (mLevel.mItem.item[i][15] == ev))) match = true;
      if (match)
      {
         eva[evan][0] = mLevel.mItem.item[i][4]+10;
         eva[evan][1] = mLevel.mItem.item[i][5]+10;
         evan++;
      }
   }

   // iterate enemies
   for (int e=0; e<100; e++)
   if ((mLevel.mEnemy.Ei[e][0] == PM_ENEMY_TYPE_VINEPOD) && (mLevel.mEnemy.Ei[e][19] == ev))
   {
      eva[evan][0] = mLevel.mEnemy.Ei[e][9] +10;
      eva[evan][1] = mLevel.mEnemy.Ei[e][10]+10;
      evan++;
   }

   // iterate lifts
   for (int l=0; l<NUM_LIFTS; l++)
      if (mLevel.mLift.cur[l].active)
         for (int s=0; s<mLevel.mLift.cur[l].num_steps; s++) // iterate steps
            if ((mLevel.mLift.stp[l][s].type == PM_LIFT_STEP_TYPE_SEND_EVENT) && (mLevel.mLift.stp[l][s].val == ev))
            {
               //printf("found a match with a lift:%d step:%d ", l, s);
               int pms = mLevel.mLift.find_previous_move_step(l, s);
               eva[evan][0] = mLevel.mLift.stp[l][pms].x + mLevel.mLift.stp[l][pms].w / 2;
               eva[evan][1] = mLevel.mLift.stp[l][pms].y + mLevel.mLift.stp[l][pms].h / 2;
               evan++;
            }
}


void mwTriggerEvent::find_event_rxrs_for_event(int ev, int &evan, int eva[][2])
/*
   finds all event receivers that match ev
   fills array eva with x and x positions
*/
{
   // iterate items
   for (int i=0; i<500; i++)
   {
      int type = mLevel.mItem.item[i][0];
      if (((type == PM_ITEM_TYPE_MESSAGE) || (type == PM_ITEM_TYPE_ALTERTILES) || (type == PM_ITEM_TYPE_DAMAGEAREA) || (type == PM_ITEM_TYPE_HIDER)) && (mLevel.mItem.item[i][1] == ev))
      {
         eva[evan][0] = mLevel.mItem.item[i][4]+10;
         eva[evan][1] = mLevel.mItem.item[i][5]+10;
         evan++;
      }
      if ((type == PM_ITEM_TYPE_TIMER) && ((mLevel.mItem.item[i][12] == ev) || (mLevel.mItem.item[i][14] == ev)) )
      {
         eva[evan][0] = mLevel.mItem.item[i][4]+10;
         eva[evan][1] = mLevel.mItem.item[i][5]+10;
         evan++;
      }
      if ((type == PM_ITEM_TYPE_START) && (mLevel.mItem.item[i][9] == ev))
      {
         eva[evan][0] = mLevel.mItem.item[i][4]+10;
         eva[evan][1] = mLevel.mItem.item[i][5]+10;
         evan++;
      }
   }

   // iterate enemies
   for (int e=0; e<100; e++)
   {
      if ((mLevel.mEnemy.Ei[e][0] == PM_ENEMY_TYPE_CLONER) && (mLevel.mEnemy.Ei[e][8] == ev))
      {
         eva[evan][0] = mLevel.mEnemy.Ef[e][0]+10;
         eva[evan][1] = mLevel.mEnemy.Ef[e][1]+10;
         evan++;
      }
      if ((mLevel.mEnemy.Ei[e][0] == PM_ENEMY_TYPE_VINEPOD) && (mLevel.mEnemy.Ei[e][18] == ev))
      {
         eva[evan][0] = mLevel.mEnemy.Ef[e][0]+10;
         eva[evan][1] = mLevel.mEnemy.Ef[e][1]+10;
         evan++;
      }
   }

   // iterate lifts
   for (int l=0; l<NUM_LIFTS; l++)
      if (mLevel.mLift.cur[l].active)
         for (int s=0; s<mLevel.mLift.cur[l].num_steps; s++) // iterate steps
            if ((mLevel.mLift.stp[l][s].type == PM_LIFT_STEP_TYPE_WAIT_EVENT) && (mLevel.mLift.stp[l][s].val == ev))
            {
               //printf("found a match with a lift:%d step:%d ", l, s);
               int pms = mLevel.mLift.find_previous_move_step(l, s);
               eva[evan][0] = mLevel.mLift.stp[l][pms].x + mLevel.mLift.stp[l][pms].w / 2;
               eva[evan][1] = mLevel.mLift.stp[l][pms].y + mLevel.mLift.stp[l][pms].h / 2;
               evan++;
            }
}




/*

why does this draw after each detection?

for (int i2=0; i2<evan; i2++)
   al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[10], 2);

could I not have a common draw at the end?
if evan == 0 nothing will happen....
the draw is repeated 11 times....

there is more to it than that...there is also the x1 and y1

*/


void mwTriggerEvent::find_and_show_event_links(int obj_type, int obj_num, int obj_ext)
{
   int eva[100][2] = { 0 };
   int evan = 0;
   int ev = 0;

   if (obj_type == PM_OBJECT_TYPE_ITEM)
   {
      int i = obj_num; // item index
      int itype = mLevel.mItem.item[i][0];
      int x1 = mLevel.mItem.item[i][4]+10;
      int y1 = mLevel.mItem.item[i][5]+10;

      if (itype == PM_ITEM_TYPE_ORB)
      {
         for (int en=10; en<14; en++) // iterate all 4 trigger events
         {
            ev = mLevel.mItem.item[obj_num][en];
            if (ev > 0) find_event_rxrs_for_event(ev, evan, eva);
         }
      }
      if (itype == PM_ITEM_TYPE_TRIGGER)
      {
         for (int en=11; en<15; en++) // iterate all 4 trigger events
         {
            ev = mLevel.mItem.item[obj_num][en];
            if (ev > 0) find_event_rxrs_for_event(ev, evan, eva);
         }
         for (int i2=0; i2<evan; i2++)
            al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[10], 2);
      }
      if (itype == PM_ITEM_TYPE_START)
      {
         ev = mLevel.mItem.item[i][9];
         if (ev > 0) find_event_txrs_for_event(ev, evan, eva);
         for (int i2=0; i2<evan; i2++)
            al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[10], 2);

      }
      if ((itype == PM_ITEM_TYPE_MESSAGE) || (itype == PM_ITEM_TYPE_ALTERTILES) || (itype == PM_ITEM_TYPE_DAMAGEAREA) || (itype == PM_ITEM_TYPE_HIDER))
      {
         ev = mLevel.mItem.item[i][1];
         if (ev > 0) find_event_txrs_for_event(ev, evan, eva);
         for (int i2=0; i2<evan; i2++)
            al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[10], 2);
      }
      if (itype == PM_ITEM_TYPE_TIMER)
      {


         ev = mLevel.mItem.item[i][12]; // input links for timer 1
         if (ev > 0) find_event_txrs_for_event(ev, evan, eva);

         ev = mLevel.mItem.item[i][14]; // input links for timer 2
         if (ev > 0) find_event_txrs_for_event(ev, evan, eva);

         for (int i2=0; i2<evan; i2++)
            al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[10], 2);



         evan = 0;
         ev = mLevel.mItem.item[i][13]; // output links for timer 1
         if (ev > 0) find_event_rxrs_for_event(ev, evan, eva);

         ev = mLevel.mItem.item[i][15]; // output links for timer 2
         if (ev > 0) find_event_rxrs_for_event(ev, evan, eva);

         for (int i2=0; i2<evan; i2++)
            al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[11], 2);
      }
   }
   if (obj_type == PM_OBJECT_TYPE_ENEMY)
   {
      int e = obj_num; // item index
      int etype = mLevel.mEnemy.Ei[e][0];

      int x1 = mLevel.mEnemy.Ef[e][0]+10;
      int y1 = mLevel.mEnemy.Ef[e][1]+10;

      if (etype == PM_ENEMY_TYPE_CLONER)
      {
         ev = mLevel.mEnemy.Ei[e][8];
         if (ev > 0) find_event_txrs_for_event(ev, evan, eva);
         for (int i2=0; i2<evan; i2++)
            al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[10], 2);
      }

      if (etype == PM_ENEMY_TYPE_VINEPOD)
      {
         ev = mLevel.mEnemy.Ei[e][18]; // input
         if (ev > 0) find_event_txrs_for_event(ev, evan, eva);
         for (int i2=0; i2<evan; i2++)
            al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[10], 2);

         evan = 0;
         ev = mLevel.mEnemy.Ei[e][19]; // output
         if (ev > 0) find_event_rxrs_for_event(ev, evan, eva);
         for (int i2=0; i2<evan; i2++)
            al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[10], 2);
      }
   }

   if (obj_type == PM_OBJECT_TYPE_LIFT)
   {
      int l = obj_num;
      int s = obj_ext;
      int type = mLevel.mLift.stp[l][s].type;

      if (type == 5) // step type "wait for trig"
      {
         // get position from previous move step
         int pms = mLevel.mLift.find_previous_move_step(l, s);
         int x1 = mLevel.mLift.stp[l][pms].x + mLevel.mLift.stp[l][pms].w / 2;
         int y1 = mLevel.mLift.stp[l][pms].y + mLevel.mLift.stp[l][pms].h / 2;

         ev = mLevel.mLift.stp[l][s].val; // get event
         if (ev > 0) find_event_txrs_for_event(ev, evan, eva);
         for (int i2=0; i2<evan; i2++)
            al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[10], 2);

      }
      if (type == 6) // step type "send event"
      {
         // get position from previous move step
         int pms = mLevel.mLift.find_previous_move_step(l, s);
         int x1 = mLevel.mLift.stp[l][pms].x + mLevel.mLift.stp[l][pms].w / 2;
         int y1 = mLevel.mLift.stp[l][pms].y + mLevel.mLift.stp[l][pms].h / 2;

         ev = mLevel.mLift.stp[l][s].val; // get event
         if (ev > 0) find_event_rxrs_for_event(ev, evan, eva);
         for (int i2=0; i2<evan; i2++)
            al_draw_line(x1, y1, eva[i2][0], eva[i2][1], mColor.pc[10], 2);
      }
   }
}



int mwTriggerEvent::is_mouse_on_trigger_item(int &obj_type, int &obj_num, int &obj_ext)
/*
works for items (trigger, orb, timer) vinepod and lift step type 6
*/
{
   int mouse_on_item = 0;

   // iterate items
   for (int x=0; x<500; x++)
   {
      int type = mLevel.mItem.item[x][0];
      if ((type == PM_ITEM_TYPE_TRIGGER) || (type == PM_ITEM_TYPE_ORB) || (type == PM_ITEM_TYPE_TIMER))
      {
         if ((mLevelEditor.gx == mLevel.mItem.item[x][4]/20) && (mLevelEditor.gy == mLevel.mItem.item[x][5]/20))
         {
            mouse_on_item = 1;
            obj_type = 2;
            obj_num = x;
            if (mLevel.mItem.item[x][0] == PM_ITEM_TYPE_TIMER)  // for timer, determine timer num based on mouse y position
            {
               int my = mLevelEditor.hy % 20;
               if (my < 10) obj_ext = 1;
               else obj_ext = 2;
            }
         }
      }
   }

   // iterate enemies
   for (int e=0; e<100; e++)
      if (mLevel.mEnemy.Ei[e][0] == PM_ENEMY_TYPE_VINEPOD)
      {
         if ((mLevelEditor.gx == mLevel.mEnemy.Ei[e][9]/20) && (mLevelEditor.gy == mLevel.mEnemy.Ei[e][10]/20))
         {
            mouse_on_item = 1;
            obj_type = 3;
            obj_num = e;
         }
      }

   // iterate lifts
   for (int l=0; l<NUM_LIFTS; l++)
      if (mLevel.mLift.cur[l].active)
         for (int s=0; s<mLevel.mLift.cur[l].num_steps; s++)
            if (mLevel.mLift.stp[l][s].type == PM_LIFT_STEP_TYPE_SEND_EVENT)
            {
               // get previous move step
               int pms = mLevel.mLift.find_previous_move_step(l, s);

               // is mouse is on step
               int x1 = mLevel.mLift.stp[l][pms].x;
               int y1 = mLevel.mLift.stp[l][pms].y;
               int x2 = mLevel.mLift.stp[l][pms].w + x1;
               int y2 = mLevel.mLift.stp[l][pms].h + y1;
               if ((mLevelEditor.hx > x1)  && (mLevelEditor.hx < x2) && (mLevelEditor.hy > y1)  && (mLevelEditor.hy < y2))
               {
                  mLevel.mLift.set_lift_to_step(l, pms);
                  mouse_on_item = 1;
                  obj_type = 4;
                  obj_ext = l;
                  obj_num = s;
               }
            }

   return mouse_on_item;
}


int mwTriggerEvent::get_trigger_item(int obj_type, int obj_num, int obj_ext, int& ti_obj_type, int& ti_obj_num, int& ti_obj_ext)
/*
   prompts to select an object that has an event sender

   pass the object that we want to link to (the receiver) int obj_type, int obj_num, int obj_ext
   works for items (orb, trigger, timer) enemies (cloner and vinepod) and lift step type 5

*/

{
   while (mInput.mouse_b[1][0]) mEventQueue.proc(1); // wait for release
   mLevel.init_level_background();
   int tx = mDisplay.SCREEN_W/2;

   int quit=0;
   int mouse_on_item = 0;

   int x2=0, y2=0, itx=0, ity=0;


   // get object position for display
   if (obj_type == PM_OBJECT_TYPE_ITEM)
   {
      x2 = mLevel.mItem.item[obj_num][4]+10;
      y2 = mLevel.mItem.item[obj_num][5]+10;
   }

   if (obj_type == PM_OBJECT_TYPE_ENEMY)
   {
      x2 = mLevel.mEnemy.Ef[obj_num][0]+10;
      y2 = mLevel.mEnemy.Ef[obj_num][1]+10;
   }

   if (obj_type == PM_OBJECT_TYPE_LIFT)
   {
      int l = obj_num;
      int s = obj_ext;
      x2 = mLevel.mLift.stp[l][s].x + mLevel.mLift.stp[l][s].w / 2;
      y2 = mLevel.mLift.stp[l][s].y + mLevel.mLift.stp[l][s].h / 2;
      int pms = mLevel.mLift.find_previous_move_step(l, s);
      x2 = mLevel.mLift.stp[l][pms].x + mLevel.mLift.stp[l][pms].w / 2;
      y2 = mLevel.mLift.stp[l][pms].y + mLevel.mLift.stp[l][pms].h / 2;
   }

   while(!quit)
   {
      mLevelEditor.redraw_background(0);
      mMiscFnx.crosshairs_full(mLevelEditor.gx*20+10, mLevelEditor.gy*20+10, 15, 1);

      mouse_on_item = is_mouse_on_trigger_item(ti_obj_type, ti_obj_num, ti_obj_ext);

      if (mouse_on_item)
      {
         if (ti_obj_type == PM_OBJECT_TYPE_ITEM)
         {
            itx = mLevel.mItem.item[ti_obj_num][4];
            ity = mLevel.mItem.item[ti_obj_num][5];
            al_draw_line(x2, y2, itx+10, ity+10, mColor.pc[10], 2);
            if (mLevel.mItem.item[ti_obj_num][0] == PM_ITEM_TYPE_TIMER)
            {
               int timer_num = ti_obj_ext;
               if (timer_num == 1)
               {
                  al_draw_rectangle(itx+1.5, ity+1.5, itx+19, ity+10, mColor.pc[9], 1);
                  al_draw_text(mFont.pixl,  mColor.pc[9],  itx+22, ity-2,  0, "timer 1");
               }
               if (timer_num == 2)
               {
                  al_draw_rectangle(itx+1.5, ity+10, itx+19, ity+19, mColor.pc[9], 1);
                  al_draw_text(mFont.pixl,  mColor.pc[9],  itx+22, ity+8,  0, "timer 2");
               }
            }
         }
         if (ti_obj_type == PM_OBJECT_TYPE_ENEMY)
         {
            if (mLevel.mEnemy.Ei[ti_obj_num][0] == PM_ENEMY_TYPE_VINEPOD)
             {
               itx = mLevel.mEnemy.Ei[ti_obj_num][9];
               ity = mLevel.mEnemy.Ei[ti_obj_num][10];
               al_draw_line(x2, y2, itx+10, ity+10, mColor.pc[10], 2);
             }
         }

         if (ti_obj_type == PM_OBJECT_TYPE_LIFT)
         {
            int l = ti_obj_ext;
            int s = ti_obj_num;
            int pms = mLevel.mLift.find_previous_move_step(l, s);
            itx = mLevel.mLift.stp[l][pms].x + mLevel.mLift.stp[l][pms].w / 2;
            ity = mLevel.mLift.stp[l][pms].y + mLevel.mLift.stp[l][pms].h / 2;
            al_draw_line(x2, y2, itx, ity, mColor.pc[10], 2);
         }
      }
      else
      {
         mTriggerEvent.find_and_show_event_links(obj_type, obj_num, obj_ext);
      }

      mLevel.draw_scaled_level_region_to_display();
      al_draw_filled_rectangle(tx-110, 78, tx+110, 146, mColor.pc[0]);
      al_draw_rectangle(       tx-110, 78, tx+110, 146, mColor.pc[15], 1);

      al_draw_text(mFont.pr8,  mColor.pc[9],  tx, 80,  ALLEGRO_ALIGN_CENTER, "Select a Trigger Object");
      al_draw_text(mFont.pr8,  mColor.pc[9],  tx, 88,  ALLEGRO_ALIGN_CENTER, "with left mouse button");
      al_draw_text(mFont.pr8,  mColor.pc[14], tx, 110, ALLEGRO_ALIGN_CENTER, "Cancel with <ESC>");
      al_draw_text(mFont.pr8,  mColor.pc[14], tx, 118, ALLEGRO_ALIGN_CENTER, "or right mouse button");

      if (mouse_on_item) al_draw_textf(mFont.pr8, mColor.pc[15], tx, 136, ALLEGRO_ALIGN_CENTER, "Trigger Object:%d", ti_obj_num);
      else               al_draw_textf(mFont.pr8, mColor.pc[15], tx, 136, ALLEGRO_ALIGN_CENTER, "No Trigger Object Selected");


      while (mInput.mouse_b[1][0])
      {
         mEventQueue.proc(1);
         if (mouse_on_item) quit = 1;
         else quit = 2;
      }
      while ((mInput.mouse_b[2][0]) || (mInput.key[ALLEGRO_KEY_ESCAPE][0]))
      {
         mEventQueue.proc(1);
         quit = 2;
      }
   }

   if (quit == 2) return 0;
   return 1;
}



void mwTriggerEvent::set_event_num_in_sender(int obj_type, int obj_num, int obj_ext, int tog, int ev)
/*
   sets trigger event num in sender
   works for orb, trigger, timer, vinepod, lift
   uses tog and item num to set event num in appropriate variable number
*/
{
   if (obj_type == PM_OBJECT_TYPE_ITEM)
   {
      int type = mLevel.mItem.item[obj_num][0];

      if (type == PM_ITEM_TYPE_ORB)
      {
         mLevel.mItem.item[obj_num][10] = 0;
         mLevel.mItem.item[obj_num][11] = 0;
         mLevel.mItem.item[obj_num][12] = 0;
         mLevel.mItem.item[obj_num][13] = 0;
         if (tog) mLevel.mItem.item[obj_num][12] = ev;
         else     mLevel.mItem.item[obj_num][10] = ev;
      }
      if (type == PM_ITEM_TYPE_TRIGGER)
      {
         mLevel.mItem.item[obj_num][11] = 0;
         mLevel.mItem.item[obj_num][12] = 0;
         mLevel.mItem.item[obj_num][13] = 0;
         mLevel.mItem.item[obj_num][14] = 0;
         if (tog) mLevel.mItem.item[obj_num][13] = ev;
         else     mLevel.mItem.item[obj_num][11] = ev;
      }
      if (type == PM_ITEM_TYPE_TIMER)
      {
         if (obj_ext == 1) mLevel.mItem.item[obj_num][13] = ev;
         if (obj_ext == 2) mLevel.mItem.item[obj_num][15] = ev;
      }
   }

   if (obj_type == PM_OBJECT_TYPE_ENEMY)
   {
      int type = mLevel.mEnemy.Ei[obj_num][0];
      if (type == PM_ENEMY_TYPE_VINEPOD) mLevel.mEnemy.Ei[obj_num][19] = ev;
   }

   if (obj_type == PM_OBJECT_TYPE_LIFT)
   {
      int l = obj_ext;
      int s = obj_num;
      mLevel.mLift.stp[l][s].val = ev;
   }
}


void mwTriggerEvent::find_event_sender_for_obj(int obj_type, int obj_num, int obj_ext, int obj_ext2)
/*
   called from an object that wants a trigger event sender set
   works for timer, alter, damage, message, start, vinepod, cloner, lifts

   prompts for a trigger sender
   finds unused event number
   sets that in both sender and receiver

*/
{
   if (obj_type == PM_OBJECT_TYPE_ITEM)
   {
      // item type of receiver
      int rx_type = mLevel.mItem.item[obj_num][0];

      // prompt to choose sender obj
      int ti_obj_type, ti_obj_ext, ti_num;
      if (get_trigger_item(PM_OBJECT_TYPE_ITEM, obj_num, rx_type, ti_obj_type, ti_num, ti_obj_ext ))
      {
         // get unused event
         int ev = get_unused_pm_event();

         // index of receiver event variable
         int rx_event_index = 1; // default for alter, damage and message
         if (rx_type == PM_ITEM_TYPE_START) rx_event_index = 9;
         if (rx_type == PM_ITEM_TYPE_TIMER)
         {
            int timer_num = obj_ext;
            if (timer_num == 1) rx_event_index = 12; // timer 1
            if (timer_num == 2) rx_event_index = 14; // timer 2
         }

         // set event num in receiver
         mLevel.mItem.item[obj_num][rx_event_index] = ev;

         // does receiver need a toggle or regular sender? ( // single event or continuous )
         int tog = 0;
         int timer_mode = obj_ext2;
         if ((rx_type == PM_ITEM_TYPE_ALTERTILES) && (mLevel.mItem.item[obj_num][3] == 3))  tog = 1; // mode 3 - toggle blocks
         if ((rx_type == PM_ITEM_TYPE_DAMAGEAREA) && (mLevel.mItem.item[obj_num][11] == 1)) tog = 1; // mode 1 - toggle damage
         if ((rx_type == PM_ITEM_TYPE_TRIGGER)    && (timer_mode == 1))                     tog = 1; // mode 1 - free run after trigger

         // set event num in sender
         set_event_num_in_sender(ti_obj_type, ti_num, ti_obj_ext, tog, ev);
      }
   }

   if (obj_type == PM_OBJECT_TYPE_ENEMY)
   {
      // enemy type of receiver
      int rx_type = mLevel.mEnemy.Ei[obj_num][0];

      // prompt to choose sender obj
      int ti_obj_type, ti_obj_ext, ti_num;
      if (get_trigger_item(PM_OBJECT_TYPE_ENEMY, obj_num, 0, ti_obj_type, ti_num, ti_obj_ext ))
      {
         // get unused event
         int ev = get_unused_pm_event();

         // set event num in receiver
         if (rx_type == PM_ENEMY_TYPE_VINEPOD) mLevel.mEnemy.Ei[obj_num][18] = ev;
         if (rx_type == PM_ENEMY_TYPE_CLONER)  mLevel.mEnemy.Ei[obj_num][8] = ev;

         // set event num in sender
         set_event_num_in_sender(ti_obj_type, ti_num, ti_obj_ext, 1, ev);
      }
   }

   if (obj_type == PM_OBJECT_TYPE_LIFT)
   {
      int ti_obj_type, ti_obj_ext, ti_num;
      if (get_trigger_item(PM_OBJECT_TYPE_LIFT, obj_num, obj_ext, ti_obj_type, ti_num, ti_obj_ext))
      {
         // get unused event
         int ev = get_unused_pm_event();

         // set event number in receiver
         mLevel.mLift.stp[obj_num][obj_ext].val = ev;

         // set event num in sender
         set_event_num_in_sender(ti_obj_type, ti_num, ti_obj_ext, 1, ev);
      }
   }
}



