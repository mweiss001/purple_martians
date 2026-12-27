// mwLift.cpp

#include "pm.h"
#include "mwLift.h"
#include "mwFont.h"
#include "mwDisplay.h"
#include "mwWidget.h"
#include "mwColor.h"
#include "mwTriggerEvent.h"
#include "mwInput.h"
#include "mwEventQueue.h"
#include "mwLevel.h"
#include "mwLevelEditor.h"
#include "mwMenu.h"
#include "mwLoop.h"
#include "mwMiscFnx.h"
#include "mwObjectViewer.h"
#include "mwScreen.h"



void mwLift::initialize()
{
   strcpy (lift_step_type_name[0],                            "BAD!");
   strcpy (lift_step_type_name[PM_LIFT_STEP_TYPE_MOVE],       "Move");
   strcpy (lift_step_type_name[PM_LIFT_STEP_TYPE_WAIT_TIMER], "Wait");
   strcpy (lift_step_type_name[PM_LIFT_STEP_TYPE_WAIT_PROX],  "Prox");
   strcpy (lift_step_type_name[PM_LIFT_STEP_TYPE_END],        "End ");
   strcpy (lift_step_type_name[PM_LIFT_STEP_TYPE_WAIT_EVENT], "REvt");
   strcpy (lift_step_type_name[PM_LIFT_STEP_TYPE_SEND_EVENT], "SEvt");
   clear_lifts();
}


void mwLift::clear_lifts()
{
   for (int l=0; l<NUM_LIFTS; l++) clear_lift(l);
}

void mwLift::clear_lift(int l)
{
   cur[l].active = 0;
   cur[l].x = 0;
   cur[l].y = 0;
   cur[l].xinc = 0;
   cur[l].yinc = 0;
   cur[l].w = 0;
   cur[l].h = 0;
   cur[l].winc = 0;
   cur[l].hinc = 0;

   cur[l].draw_mode = 0;
   cur[l].draw_mode_val1 = 0;
   cur[l].draw_mode_val2 = 0;
   cur[l].draw_mode_val3 = 0;
   cur[l].draw_mode_val4 = 0;

   cur[l].mode = 0;
   cur[l].mode_countdown_timer = 0;
   cur[l].mode_reset_value = 0;
   cur[l].current_step = 0;
   cur[l].num_steps = 0;
   cur[l].limit_type = 0;
   cur[l].limit_counter = 0;
   strcpy(cur[l].lift_name, "");

   // clear lift steps
   for (int s=0; s<40; s++) clear_lift_step(l, s);
}


void mwLift::clear_lift_step(int l, int s)
{
   stp[l][s].flags = 0;
   stp[l][s].type = 0;
   stp[l][s].color = 0;
   stp[l][s].x    = 0;
   stp[l][s].y    = 0;
   stp[l][s].w    = 0;
   stp[l][s].h    = 0;
   stp[l][s].val  = 0;
}

void mwLift::copy_lift_from_other_instance(int l, const mwLift &other, int other_l)
{
   cur[l] = other.cur[other_l];
   for (int s=0; s<40; s++) // copy steps
      stp[l][s] = other.stp[other_l][s];
}


void mwLift::construct_lift_step(int l, int s, int type, int val)
{
   clear_lift_step(l, s);

   // default values
   int flags = 0;
   int color = 15;
   int x=0;
   int y=0;
   int w=20;
   int h=20;


   int previous_step = 0;
   if (type == PM_LIFT_STEP_TYPE_MOVE) // find previous move step
   {
      previous_step = find_previous_move_step(l, s);

      // get flags and color
      flags = stp[l][previous_step].flags;
      color = stp[l][previous_step].color;

      // copy from previous move step
      x  = stp[l][previous_step].x;
      y  = stp[l][previous_step].y;
      w  = stp[l][previous_step].w;
      h  = stp[l][previous_step].h;
      val = stp[l][previous_step].val;

   }
   else // find any previous step
   {
      previous_step = find_previous_step(l, s);

      // get flags and color
      flags = stp[l][previous_step].flags;
      color = stp[l][previous_step].color;
   }

   stp[l][s].type = type;
   stp[l][s].flags = flags;
   stp[l][s].color = color;

   stp[l][s].x    = x;
   stp[l][s].y    = y;
   stp[l][s].w    = w;
   stp[l][s].h    = h;
   stp[l][s].val  = val;


}


int mwLift::get_num_lifts()
{
   int nl = 0;
   for (int l=0; l<NUM_LIFTS; l++)
      if (cur[l].active) nl++;
   return nl;
}

int mwLift::get_next_lift(int l)
{
   if (++l >= NUM_LIFTS) l = 0;
   while (!cur[l].active)
   {
      if (++l >= NUM_LIFTS) l = 0;
   }
   return l;
}

int mwLift::get_prev_lift(int l)
{
   if (--l < 0) l = NUM_LIFTS-1;
   while (!cur[l].active)
   {
      if (--l < 0) l = NUM_LIFTS-1;
   }
   return l;
}

void mwLift::show_all_lifts()
{
   char msg[2000];
   int text_pos = 0;
   al_set_target_backbuffer(mDisplay.display);
   al_clear_to_color(al_map_rgb(0,0,0));
   al_draw_textf(mFont.pr8, mColor.pc[13], 10, text_pos*8, 0, "number of lifts:%d", get_num_lifts());
   text_pos++;
   for (int l=0; l<NUM_LIFTS; l++) // iterate lifts
      if (cur[l].active)
      {
         int x1 = cur[l].x;
         int y1 = cur[l].y;
         int x2 = cur[l].x + cur[l].w;
         int y2 = cur[l].y + cur[l].h;
         int w  = cur[l].w;
         int h  = cur[l].h;
         int mode = cur[l].mode;

         int v1 = cur[l].mode_countdown_timer;
         int v2 = cur[l].mode_reset_value;

         int col  = stp[l][0].color; // color from step 0

         int ns = cur[l].num_steps;

         int dm = cur[l].draw_mode;
         int dm1 = cur[l].draw_mode_val1;
         int dm2 = cur[l].draw_mode_val2;
         int dm3 = cur[l].draw_mode_val3;
         int dm4 = cur[l].draw_mode_val4;

         sprintf(msg,"lift:%-2d  x:%-4d y:%-4d w:%-4d h:%-4d x2:%-4d y2:%-4d mode:%d v1:%d v2:%d col:%-2d ns:%-2d  name:%s dm:%d dm1:%d dm2:%d dm3:%d dm4:%d ",
                       l, x1, y1, w, h, x2, y2, mode, v1, v2, col, ns, cur[l].lift_name, dm, dm1, dm2, dm3, dm4 );
         al_draw_text(mFont.pr8, mColor.pc[10], 10, text_pos*8, 0, msg);
         text_pos++;

         for (int s=0; s<cur[l].num_steps; s++) // iterate steps
         {
            int x    = stp[l][s].x;
            int y    = stp[l][s].y;
            int w    = stp[l][s].w;
            int h    = stp[l][s].h;
            int val  = stp[l][s].val;

//            int type = stp[l][s].type & 31;
//            int step_color = (stp[l][s].type >> 28) & 15;

            int type = stp[l][s].type;
            int step_color = stp[l][s].color;

            int color = 9;
            char typemsg[10];
            if ((type >0) && (type < 7))
            {
               sprintf(typemsg,"%s", lift_step_type_name[type] );
               if (type == 1) color = 9; // green for move
               if (type == 2) color = 6; // tan for wait time
               if (type == 3) color = 6; // tan for wait prox
               if (type == 4) color = 5; // green for end step
               if (type == 5) color = 4; // dk red for wait event
               if (type == 6) color = 13; // lt blue for send event
            }
            else
            {
               sprintf(typemsg,"bad step");
               color = 14;
            }
            mMiscFnx.printBits(4, &stp[l][s].flags);
            al_draw_textf(mFont.pr8, mColor.pc[color], 10, text_pos*8, 0, " step:%-2d x:%-4d y:%-4d w:%-4d h:%-4d val:%-4d type:%d (%s) col:%2d ", s, x, y, w, h, val, type, typemsg, step_color);
            //al_draw_textf(mFont.pr8, mColor.pc[color], 10, text_pos*8, 0, " step:%-2d x:%-4d y:%-4d w:%-4d h:%-4d val:%-4d type:%d (%s) col:%2d ", s, x, y, w, h, val, type, typemsg, step_color);
            text_pos++;
         }
      }
   al_flip_display();
   mInput.tsw(); // wait for keypress
}




void mwLift::set_size_from_previous_step(int lift, int step)
{
   int pms = find_previous_move_step(lift, step); // searches back from passed step until a move step is found
   if (pms != -1)
   {
      stp[lift][step].w = stp[lift][pms].w;
      stp[lift][step].h = stp[lift][pms].h;
   }
}

int mwLift::find_previous_move_step(int lift, int step) // searches back from passed step until a move step is found
{
   if (step == 0) step = 40; // if started at step 0, start searching back from end to get last move step
   while (step)
   {
      step--;
      if (stp[lift][step].type == PM_LIFT_STEP_TYPE_MOVE) return step;
   }
   printf("could not find move step!!\n");
   return -1; // bad !!!
}


int mwLift::find_previous_step(int lift, int step)
{
   if (step == 0) return cur[lift].num_steps-1;
   else return step-1;
}



void mwLift::erase_lift(int lift)
{
   for (int l=lift; l<NUM_LIFTS-1; l++)
   {
      // check if lift number is referenced in bd or trigger
      for (int i=0; i<500; i++)
         if (((mLevel.mItem.item[i][0] == PM_ITEM_TYPE_TRIGGER) && (mLevel.mItem.item[i][3] & PM_ITEM_TRIGGER_LIFT_ON)) || ((mLevel.mItem.item[i][0] == PM_ITEM_TYPE_DAMAGEAREA) && (mLevel.mItem.item[i][3] & PM_ITEM_DAMAGE_LIFT_ON)))
            if (mLevel.mItem.item[i][10] == l+1) mLevel.mItem.item[i][10] = l; // change link to new lift

      // slide down to close hole in array
      cur[l] = cur[l+1];
      for (int s=0; s<40; s++)
         stp[l][s] = stp[l+1][s];
   }

   // no need to erase last lift because a blank one past it will be copied over it
   // except in the case that there is no blank one past it...
   if (get_num_lifts() == 40)
   {
      clear_lift(39);  // clear last lift
      for (int s=0; s<40; s++) clear_lift_step(39, s); // clear last lift's steps
   }
}

void mwLift::delete_lift_step(int l, int step)
{
   for (int x=step; x<cur[l].num_steps-1; x++)   // slide all down
   {
      stp[l][x].x    = stp[l][x+1].x ;
      stp[l][x].y    = stp[l][x+1].y ;
      stp[l][x].w    = stp[l][x+1].w ;
      stp[l][x].h    = stp[l][x+1].h ;
      stp[l][x].val  = stp[l][x+1].val ;
      stp[l][x].flags = stp[l][x+1].flags ;
      stp[l][x].color     = stp[l][x+1].color;
      stp[l][x].type = stp[l][x+1].type;
   }
   cur[l].num_steps--;
}

void mwLift::lift_setup() // set all lifts to step 0
{
   for (int l=0; l<NUM_LIFTS; l++)
      if (cur[l].active) set_lift_to_step(l, 0);
}

int mwLift::get_empty_lift() // find an inactive lift
{
   for (int l=0; l<NUM_LIFTS; l++)
      if (!cur[l].active) return l;
   return -1;
}

int mwLift::create_lift()
{
   // find an inactive lift
   int l = get_empty_lift();
   if (l > -1)
   {
      clear_lift(l);
      cur[l].active = 1;
      cur[l].draw_mode = 1;
      cur[l].draw_mode_val1 = 880;

      // construct initial step
      stp[l][0].type = PM_LIFT_STEP_TYPE_MOVE;
      stp[l][0].flags = PM_LIFT_SOLID_PLAYER | PM_LIFT_SOLID_ENEMY | PM_LIFT_SOLID_ITEM;
      stp[l][0].color = 10;
      stp[l][0].w = 80;
      stp[l][0].h = 20;
      stp[l][0].val = 20;
      cur[l].num_steps = 1;

      // next step
      cur[l].num_steps++;

      if (mMiscFnx.getxy("Lift Initial Position", PM_OBJECT_TYPE_LIFT, l, 0) == 1)
      {
         // add END step
         construct_lift_step(l, 1, PM_LIFT_STEP_TYPE_END, 0);
         cur[l].num_steps = 2;

         // continue to add step until quit
         insert_steps_until_quit(l, 1);

         // open in viewer
         mObjectViewer.object_viewer(PM_OBJECT_TYPE_LIFT, l);

         return 1;
      }
      else
      {
         erase_lift(l);
         return 0;
      }
   }
   else
   {
      al_show_native_message_box(mDisplay.display, "Error", "Error creating lift", "Lift list full!", NULL, ALLEGRO_MESSAGEBOX_ERROR);
      return 0;
   }
}

void mwLift::move_lift_step(int lift, int step)
{
   if (stp[lift][step].type == PM_LIFT_STEP_TYPE_MOVE) mMiscFnx.getxy("Step Position", PM_OBJECT_TYPE_LIFT,  lift, step);
}

int mwLift::get_new_lift_step(int lift, int step)
{
   int bts = 16;
   // step is a new blank step already created for us
   // if we return 99 the step will be erased

   // position the menu on top of the step we are inserting before
   // int sty = 53 + (step + 9) * bts;

   int sty = mLevelEditor.mWM.mW[7].rect.y1 + 44 + (step + 10) * bts;

   if (sty > mDisplay.SCREEN_H-60) sty = mDisplay.SCREEN_H-60;

   int num_of_step_types = 6;
   int sth = (num_of_step_types * 12) + 28;
   int sty2 = sty + sth;

   int fc = 14; // frame color
   int tc = 15; // text color

   int xc = (mLevelEditor.mWM.mW[7].rect.x1 + mLevelEditor.mWM.mW[7].rect.x2)/2;

   al_draw_filled_rectangle(xc-98, sty-8, xc+96, sty2, mColor.pc[fc+192]); // erase to background color
   al_draw_rectangle       (xc-98, sty-8, xc+96, sty2, mColor.pc[fc], 1); // frame

   al_set_mouse_xy(mDisplay.display, xc * mDisplay.display_transform_double, (sty+24) * mDisplay.display_transform_double); // position the mouse

   int quit = 0;
   while (!quit)
   {
      al_rest(0.02);
      al_flip_display();
      mEventQueue.proc(1);
      if ((mInput.mouse_b[2][0]) || (mInput.key[ALLEGRO_KEY_ESCAPE][0])) quit = 99;
      al_draw_textf(mFont.pr8, mColor.pc[fc], xc, sty-6, ALLEGRO_ALIGN_CENTER, "Insert New Step %d", step);
      al_draw_text(mFont.pr8, mColor.pc[tc], xc, sty+5, ALLEGRO_ALIGN_CENTER, "Select Step Type");
      al_draw_rectangle(xc-98, sty+3, xc+96, sty+14, mColor.pc[fc], 1); // frame
      int c1 = 14+64; // button color
      int c2 = 15; // text color
      int c3 = 15; // highlight color
      int bts = 14;
      int ya = sty+2+bts;
      if (mWidget.mButton(5, xc, 0, ya, bts,   1, 2, 0, 1,    c1, c2, c3, 0, 0, "Move", 0))
      {
         construct_lift_step(lift, step, PM_LIFT_STEP_TYPE_MOVE, 20);
         set_size_from_previous_step(lift, step);
         if (mMiscFnx.getxy("Step Position", PM_OBJECT_TYPE_LIFT, lift, step) != 1) quit = 99;
         quit = 1;
      }
      if (mWidget.mButton(5, xc, 0, ya, bts,   1, 2, 0, 1,    c1, c2, c3, 0, 0, "Wait For Time", 0))  { construct_lift_step(lift, step, PM_LIFT_STEP_TYPE_WAIT_TIMER, 100); quit = 1; }
      if (mWidget.mButton(5, xc, 0, ya, bts,   1, 2, 0, 1,    c1, c2, c3, 0, 0, "Wait For Prox", 0))  { construct_lift_step(lift, step, PM_LIFT_STEP_TYPE_WAIT_PROX,  80); quit = 1; }
      if (mWidget.mButton(5, xc, 0, ya, bts,   1, 2, 0, 1,    c1, c2, c3, 0, 0, "Wait For Event", 0)) { construct_lift_step(lift, step, PM_LIFT_STEP_TYPE_WAIT_EVENT, 0); quit = 1; }
      if (mWidget.mButton(5, xc, 0, ya, bts,   1, 2, 0, 1,    c1, c2, c3, 0, 0, "Send Event", 0))     { construct_lift_step(lift, step, PM_LIFT_STEP_TYPE_SEND_EVENT, 0); quit = 1; }
      if (mWidget.mButton(5, xc, 0, ya, bts,   1, 2, 0, 1,    c1, c2, c3, 0, 0, "Done", 0))           quit = 99;
   } // end of while (!quit)
   return quit;
}


int mwLift::insert_lift_step(int lift, int step) // inserts a step in 'lift' before 'step'
{
   int bts = 16;
   int ret = 0;

   // increment the number of steps
   if (++cur[lift].num_steps > 40)
   {
      cur[lift].num_steps--;
      ret = 0;
      al_show_native_message_box(mDisplay.display, "Error", "Error creating lift step", "40 steps is the maximum", NULL, ALLEGRO_MESSAGEBOX_ERROR);
   }
   else
   {
      // slide steps down to make room for new step
      for (int x=cur[lift].num_steps-2; x>=step; x--)
      {
         stp[lift][x+1].x    = stp[lift][x].x;
         stp[lift][x+1].y    = stp[lift][x].y;
         stp[lift][x+1].w    = stp[lift][x].w;
         stp[lift][x+1].h    = stp[lift][x].h;
         stp[lift][x+1].val  = stp[lift][x].val;
         stp[lift][x+1].flags = stp[lift][x].flags;
         stp[lift][x+1].type = stp[lift][x].type;
         stp[lift][x+1].color = stp[lift][x].color;
      }
      clear_lift_step(lift, step);
      int step_ty = mLevelEditor.mWM.mW[7].rect.y1+ 38 + 7 * bts;
      draw_steps(mLevelEditor.mWM.mW[7].rect.x1+1, mLevelEditor.mWM.mW[7].rect.x2-1, step_ty, lift, step, step, 1);     // show lift steps
      if (get_new_lift_step(lift, step) == 99) // cancelled
      {
         delete_lift_step(lift, step);
         ret = 0;
      }
      else ret = 1;
   }
   return ret;
}

void mwLift::insert_steps_until_quit(int lift, int step)
{
   while (insert_lift_step(lift, step)) step++;
}


void mwLift::set_all_steps(int l, int s, int what)
{
   // size
   if (what == 1)
   {
      for (int si=0; si<cur[l].num_steps; si++) // iterate steps
      {
         if (stp[l][si].type == PM_LIFT_STEP_TYPE_MOVE)
         {
            stp[l][si].w = stp[l][s].w;
            stp[l][si].h = stp[l][s].h;
         }
      }
   }
   // color
   if (what == 2)
   {
      for (int si=0; si<cur[l].num_steps; si++)      // iterate steps
         stp[l][si].color = stp[l][s].color;
   }
   // flags
   if (what == 3)
   {
      for (int si=0; si<cur[l].num_steps; si++)      // iterate steps
         stp[l][si].flags = stp[l][s].flags;
   }
}


void mwLift::step_popup_menu(int lift, int step)
{
   int smx = mInput.mouse_x;
   int smy = mInput.mouse_y;

   if (smx > mDisplay.SCREEN_W-100) smx = mDisplay.SCREEN_W-100;
   if (smy > mDisplay.SCREEN_H-100) smy = mDisplay.SCREEN_H-100;
   if (smx < 100) smx = 100;
   if (smy < 30) smy = 30;

   al_set_system_mouse_cursor(mDisplay.display, ALLEGRO_SYSTEM_MOUSE_CURSOR_DEFAULT);
   al_set_mouse_xy(mDisplay.display, smx * mDisplay.display_transform_double, smy * mDisplay.display_transform_double);

   mEventQueue.proc(1); // to deal with mouse warp

   // full menu
   sprintf(mMenu.menu_string[0],"Lift:%d Step:%d", lift+1, step);
   sprintf(mMenu.menu_string[1],"---------------");
   sprintf(mMenu.menu_string[2],"Cancel");
   sprintf(mMenu.menu_string[3],"Move Step %d", step);
   sprintf(mMenu.menu_string[4],"Delete Step %d", step);
   sprintf(mMenu.menu_string[5],"Insert Steps");
   sprintf(mMenu.menu_string[6],"Size=Prev Step");
   sprintf(mMenu.menu_string[7],"end");


   // special case for first step (don't allow delete or insert, only move )
   if (step == 0)
   {
      sprintf(mMenu.menu_string[3],"Move Step %d", step);
      sprintf(mMenu.menu_string[4],"Apply Size to All");
      sprintf(mMenu.menu_string[5],"Apply Color to All");
      sprintf(mMenu.menu_string[6],"Apply Flags to All");
      sprintf(mMenu.menu_string[7],"end");
         switch (mMenu.pmenu(6, 13, -20, 2))
         {
            case 3: move_lift_step(lift, step); break;
            case 4: set_all_steps(lift, step, 1); break;
            case 5: set_all_steps(lift, step, 2); break;
            case 6: set_all_steps(lift, step, 3); break;
         }
   }
   // special case for last step (don't allow move or delete, only insert)
   else if (step == cur[lift].num_steps-1)
   {
      strcpy (mMenu.menu_string[3],"Insert Steps");
      sprintf(mMenu.menu_string[4],"end");
      if (mMenu.pmenu(6, 13, -20, 2) == 3) insert_steps_until_quit(lift, step);
   }
   else // regular step (not first or last)
   {
      if (stp[lift][step].type == PM_LIFT_STEP_TYPE_MOVE) // only allow move for step type 1
      {
         sprintf(mMenu.menu_string[3],"Move Step %d", step);
         sprintf(mMenu.menu_string[4],"Delete Step %d", step);
         sprintf(mMenu.menu_string[5],"Insert Steps");
         sprintf(mMenu.menu_string[6],"Get Size From Prev");

         sprintf(mMenu.menu_string[7],"Apply Size to All");
         sprintf(mMenu.menu_string[8],"Apply Color to All");
         sprintf(mMenu.menu_string[9],"Apply Flags to All");

         sprintf(mMenu.menu_string[10],"end");
         switch (mMenu.pmenu(6, 13, -20, 2))
         {
            case 3: move_lift_step(lift, step); break;
            case 4: delete_lift_step(lift, step); break;
            case 5: insert_steps_until_quit(lift, step); break;
            case 6: set_size_from_previous_step(lift, step); break;
            case 7: set_all_steps(lift, step, 1); break;
            case 8: set_all_steps(lift, step, 2); break;
            case 9: set_all_steps(lift, step, 3); break;
         }
      }
      else
      {
         sprintf(mMenu.menu_string[3],"Delete Step %d", step);
         sprintf(mMenu.menu_string[4],"Insert Steps");
         sprintf(mMenu.menu_string[5],"end");
         switch (mMenu.pmenu(6, 13, -20, 2))
         {
            case 3: delete_lift_step(lift, step); break;
            case 4: insert_steps_until_quit(lift, step); break;
         }
      }
   }
}

int mwLift::draw_current_step_buttons(int x1, int x2, int y, int l, int s, int d)
{
   char msg[1024];
   int bts = 16; // button height
   int fs = 14;  // frame_size
   int xa = x1+fs;
   int xb = x2-fs;
   int ya = y+fs;
   int c1 = 9;

   // step details text header button
   sprintf(msg, "Step %d - Unkown",  s);
   switch (stp[l][s].type)
   {
      case 1:  sprintf(msg, "Step %d - Move and Resize",  s);  break;
      case 2:  sprintf(msg, "Step %d - Wait For Timer",   s);  break;
      case 3:  sprintf(msg, "Step %d - Wait For Player",  s);  break;
      case 4:  sprintf(msg, "Step %d - Ending Step",      s);  break;
      case 5:  sprintf(msg, "Step %d - Wait For Event",   s);  break;
      case 6:  sprintf(msg, "Step %d - Send Event",       s);  break;
   }
   mWidget.mButton(0, xa, xb,   1, ya, bts-2,    1, 2, 0, 1,   10, 0, 15, 0, 0, msg,   d);
   ya+=bts;

   // default buttons
   int col = stp[l][s].color;
   sprintf(msg, "Step Color:%d", col);
   mWidget.mButton(0, xa, xb,   1, ya, bts-2,    1, 2, 0, 1,   col, 0, 15, 0, 0, msg,   d);
   ya+=bts;

   mWidget.mColorSelect(0, xa, xb, ya, bts, 1, col, "Select Lift Step Color", d);
   stp[l][s].color = col;


   int dim = 48;
   int c2 = 14;
   int c3 = 15;

   mWidget.mButtonToggleFlag(0, xa, xb,  ya, bts,    1, 2, 0, 0,    0, 0, stp[l][s].flags, PM_LIFT_NO_DRAW,       "Draw Lift",             "Hide Lift",              c2, c2+dim, c3, c3+dim, 0, 0, 0);
   mWidget.mButtonToggleFlag(0, xa, xb,  ya, bts,    1, 2, 0, 0,    0, 0, stp[l][s].flags, PM_LIFT_SOLID_PLAYER,  "Solid for Player:OFF",  "Solid for Player:ON ",   c2+dim, c2, c3+dim, c3, 0, 0, 0);
   mWidget.mButtonToggleFlag(0, xa, xb,  ya, bts,    1, 2, 0, 0,    0, 0, stp[l][s].flags, PM_LIFT_SOLID_ENEMY,   "Solid for Enemy:OFF ",  "Solid for Enemy:ON  ",   c2+dim, c2, c3+dim, c3, 0, 0, 0);
   mWidget.mButtonToggleFlag(0, xa, xb,  ya, bts,    1, 2, 0, 0,    0, 0, stp[l][s].flags, PM_LIFT_SOLID_ITEM,    "Solid for Item:OFF  ",  "Solid for Item:ON   ",   c2+dim, c2, c3+dim, c3, 0, 0, 0);
   mWidget.mButtonToggleFlag(0, xa, xb,  ya, bts,    1, 2, 0, 0,    0, 0, stp[l][s].flags, PM_LIFT_HIDE_LINES,    "Draw Lift Lines",       "Hide Lift Lines",        c2, c2+dim, c3, c3+dim, 0, 0, 0);

   // specific buttons
   switch (stp[l][s].type)
   {
      case 1: // move and resize
         mWidget.mStepSliderInt(0, xa, xb,  1, ya, bts-1,  2, 2, 1, 1,  13, 13, 15, 15, 15,0, 0,  stp[l][s].val, 1000, 1, 1,  1, 10, "Speed:",  1, d); ya+=bts+1;
         mWidget.mStepSliderInt(0, xa, xb,  1, ya, bts-1,  2, 2, 1, 1,  13, 13, 15, 15, 15,0, 0,  stp[l][s].w,   1600, 0, 20, 1, 10, "Width:",  1, d); ya+=bts+1;
         mWidget.mStepSliderInt(0, xa, xb,  1, ya, bts-1,  2, 2, 1, 1,  13, 13, 15, 15, 15,0, 0,  stp[l][s].h,   1600, 0, 20, 1, 10, "Height:", 1, d); ya+=bts+1;
         mWidget.mStepSliderInt(0, xa, xb,  1, ya, bts-1,  2, 2, 1, 1,  13, 13, 15, 15, 15,0, 0,  stp[l][s].x,   1999, 0, 20, 1, 10, "X:",      1, d); ya+=bts+1;
         mWidget.mStepSliderInt(0, xa, xb,  1, ya, bts-1,  2, 2, 1, 1,  13, 13, 15, 15, 15,0, 0,  stp[l][s].y,   1999, 0, 20, 1, 10, "Y:",      1, d); ya+=bts+1;

      break;
      case 2: // wait time
         mWidget.mStepSliderInt(0, xa, xb,  1, ya, bts-1,  2, 2, 1, 1,  13, 13, 15, 15, 15,0, 0,  stp[l][s].val, 2000, 1, 1,  1, 10, "Timer:",  1, d); ya+=bts+1;

      break;
      case 3: // wait prox
         mWidget.mStepSliderInt(0, xa, xb,  1, ya, bts-1,  2, 2, 1, 1,  13, 13, 15, 15, 15,0, 0,  stp[l][s].val, 200, 1, 1,  1, 10, "Distance:",  1, d); ya+=bts+1;
      break;
      case 4: // end step
         mWidget.mButtonPD(0, xa, xb, ya, bts,  2, 2,     c1, c1, c1, 15, 1, 505, stp[l][s].val, d); // lift step end step mode
      break;
      case 5: // wait trigger
         mWidget.mStepSliderInt(0, xa, xb,  1, ya, bts-1,  2, 2, 1, 1,  13, 13, 15, 15, 15,0, 0,  stp[l][s].val, 99, 1, 1,  1, 10, "Event:",  1, d); ya+=bts+1;
         if (mWidget.mButton(0, xa, xb,   1, ya, bts-2,    1, 2, 0, 1,   13, 0, 15, 0, 0, "Set Trigger",   d)) mTriggerEvent.find_event_sender_for_obj(PM_OBJECT_TYPE_LIFT, l, s, 0);
         ya+=bts;
      break;
      case 6: // send trigger
         mWidget.mStepSliderInt(0, xa, xb,  1, ya, bts-1,  2, 2, 1, 1,  13, 13, 15, 15, 15,0, 0,  stp[l][s].val, 99, 1, 1,  1, 10, "Event:",  1, d); ya+=bts+1;
      break;
   }


   // frame and title
   int y1 = y;
   int y2 = ya-bts+(fs*2);
   for (int q=0; q<fs; q++)
      al_draw_rectangle(x1+q, y1+q, x2-q, y2-q, mColor.pc[10+(q*16)], 1);
   al_draw_text(mFont.pr8, mColor.pc[15], (x1+x2)/2, y1+2, ALLEGRO_ALIGN_CENTER, "Current Step Details");
   return y2-y1+2; // return how much y space was used
}

void mwLift::draw_step_button(int xa, int xb, int ty1, int ty2, int l, int s, int rc, int d)
{
   int t = stp[l][s].type;
   int v = stp[l][s].val;
   int c = stp[l][s].color;

   if (stp[l][s].flags & PM_LIFT_NO_DRAW) c = 0;
   int x1 = xa;
   int x2 = x1 + 26; // first column (step number) is fixed size
   int x3 = x2 + 26; // second column (color)   is fixed size
   int x4 = x3 + 42; // third  column (type)   is fixed size
   if (s == -1) // show row headers
   {
      mWidget.mButton(0, x1, x2-2, 0, ty1, ty2-2,  1, 2, 0, 1,   rc, 0, 15, 0, 0, "#",        1);
      mWidget.mButton(0, x2, x3-2, 0, ty1, ty2-2,  1, 2, 0, 1,   rc, 0, 15, 0, 0, "C",        1);
      mWidget.mButton(0, x3, x4-2, 0, ty1, ty2-2,  1, 2, 0, 1,   rc, 0, 15, 0, 0, "Type",     1);
      mWidget.mButton(0, x4, xb-0, 0, ty1, ty2-2,  1, 2, 0, 21,  rc, 0, 15, 0, 0, "Details",  1);
   }
   else
   {
      char msg[80];

      sprintf(msg, "%d", s);
      mWidget.mButton(0, x1, x2-2, 0, ty1, ty2-2,  1, 2, 0, 1,   rc, 0, 15, 0, 0, msg,   1);

      sprintf(msg, "%d", c);
      mWidget.mButton(0, x2, x3-2, 0, ty1, ty2-2,  1, 2, 0, 1,   c, 0, 15, 0, 0, msg,   1);

      sprintf(msg, "----");
      if (t == 1)  sprintf(msg, "Move");
      if (t == 2)  sprintf(msg, "Wait");
      if (t == 3)  sprintf(msg, "Wait");
      if (t == 4)  sprintf(msg, "End ");
      if (t == 5)  sprintf(msg, "Wait");
      if (t == 6)  sprintf(msg, "Send");
      mWidget.mButton(0, x3, x4-2, 0, ty1, ty2-2,  1, 2, 0, 1,   rc, 0, 15, 0, 0, msg,   1);

      sprintf(msg, "blank");
      if (t == 1)  sprintf(msg, "and Resize [speed:%d]", v);
      if (t == 2)  sprintf(msg, "for Timer:%d", v);
      if (t == 3)  sprintf(msg, "for Player prox:%d", v);
      if (t == 5)  sprintf(msg, "for Event:%d", v);
      if (t == 6)  sprintf(msg, "Event:%d", v);
      if (t == 4)
      {
         sprintf(msg, "Step - undefined val");
         if (v == 0) sprintf(msg, "Step - Loop to Start");
         if (v == 1) sprintf(msg, "Step - Warp to Start");
         if (v == 2) sprintf(msg, "Step - Freeze Here");
      }
      mWidget.mButton(0, x4, xb, 0, ty1, ty2-2,  1, 2, 0, 21,   rc, 0, 15, 0, 0, msg,   1);
   }
}

int mwLift::draw_steps(int x1, int x2, int y, int lift, int current_step, int highlight_step, int d)
{
   int bts = 16;
   int fs = 14; // frame_size
   int a = 0;
   int xa = x1+fs;
   int xb = x2-fs;
   int ya = y+fs;

   // draw title step
   draw_step_button(xa, xb, ya+(a)*bts, ya+(a+1)*bts-1, lift, -1, 13, d); a++;

   // draw steps
   for (int step=0; step<cur[lift].num_steps; step++)
   {
      int color = 13;
      if (step == current_step) color = 10;
      draw_step_button(xa, xb, ya+(a)*bts, ya+(a+1)*bts-1, lift, step, color, d); a++;
   }

   // show outline around highlighted step
   int hs = highlight_step+1;
   if (hs > -1) al_draw_rounded_rectangle(xa, ya+hs*bts, xb, ya+(hs+1)*bts-3, 2, 2, mColor.pc[14], 2);

   int y1 = y;
   int y2 = y1+a*bts+fs*2;
   int ci = 16; //color inc
   for (int q=0; q<fs; q++)
      al_draw_rectangle(x1+q, y1+q, x2-q, y2-q, mColor.pc[12+32+(q*ci)], 1);
   al_draw_text(mFont.pr8, mColor.pc[15], (x1+x2)/2, y1+2, ALLEGRO_ALIGN_CENTER, "List of Steps");

   return fs*2 + (cur[lift].num_steps + 1) * bts; // return how much y space was used
}


void mwLift::set_lift_to_step(int l, int s)
{
   // set current step to passed step
   // set current incs to zero

   // if passed step is a move step:
   // - use that step to set lift xywh
   // - set limit and limit counter to immediately advance to next step

   // if passed step is not a move step:
   // - set limit and limit counter from passed step
   // - find prev move step and use that to set lift xywh

   cur[l].current_step = s;
   int step_type = stp[l][s].type;

   // set incs to 0
   cur[l].xinc = 0;
   cur[l].yinc = 0;
   cur[l].winc = 0;
   cur[l].hinc = 0;

   if ((step_type) == PM_LIFT_STEP_TYPE_MOVE)
   {
      cur[l].limit_type    = 2;   // type 2 - wait for time
      cur[l].limit_counter = 0;   // no wait, immediate next mode
   }
   else
   {
      cur[l].limit_type    = step_type;
      cur[l].limit_counter = stp[l][s].val;
      s = find_previous_move_step(l, s);
   }
   // get pos and size from step
   cur[l].x = stp[l][s].x;
   cur[l].y = stp[l][s].y;
   cur[l].w = stp[l][s].w;
   cur[l].h = stp[l][s].h;
}


bool mwLift::is_player_riding_lift(int l, int &pr)
{
   for (int p=0; p<NUM_PLAYERS; p++)
      if (m_parent.mPlayer.is_player_active_and_not_paused(p))
         if ((m_parent.mPlayer.syn[p].player_ride) && (l == m_parent.mPlayer.syn[p].player_ride - 32))
         {
            pr = p; // player is riding this lift
            return true;
         }
   return false;
}


void mwLift::draw_lift_line(int l)
{
   int s = cur[l].current_step;
   int flags = stp[l][s].flags;

   if ((!(flags & PM_LIFT_HIDE_LINES)) || (mLoop.level_editor_running))

   if (cur[l].num_steps > 1) // only draw lines if more than one step
   {
      int col = 15; // default color, always overwritten from step

      // get start position from center of step 0
      float sx = stp[l][0].x + stp[l][0].w / 2;
      float sy = stp[l][0].y + stp[l][0].h / 2;
      float px = sx; // previous
      float py = sy;
      float nx = 0;  // next
      float ny = 0;

      for (int s=0; s<cur[l].num_steps; s++) // cycle steps
      {
         if (stp[l][s].type == PM_LIFT_STEP_TYPE_MOVE) // filter for move steps
         {
            // get center of step
            nx = stp[l][s].x + stp[l][s].w / 2;
            ny = stp[l][s].y + stp[l][s].h / 2;

            if (!(stp[l][s].flags & PM_LIFT_HIDE_LINES))
            {
               col = stp[l][s].color;

               al_draw_line( px, py, nx, ny, mColor.pc[col], 1);
               if (mLoop.eco_draw)
               {
                  // al_draw_filled_circle(nx, ny, 2, mColor.pc[col]);
               }
               else
               {
                  for (int c=3; c>=0; c--)
                     al_draw_filled_circle(nx, ny, c, mColor.pc[(col - 96) + c*48]);
               }
            }

            px = nx;
            py = ny;
         }
      }
      if (!(stp[l][0].flags & PM_LIFT_HIDE_LINES))
      {
         col = stp[l][0].color;
         al_draw_line(sx, sy, nx, ny, mColor.pc[col], 1); // draw line from last to first
      }

   }
}

// this is it....the one base function that draws a lift
void mwLift::draw_lift(int l, mwRect<float> lr)
{
   int draw_mode = cur[l].draw_mode;

   if ((draw_mode) || (mLoop.level_editor_running))
   {
      // in eco draw mode, force mode to plain rect
      if (mLoop.eco_draw) draw_mode = 3;

      int s = cur[l].current_step;
      int col = stp[l][s].color;
      int flags = stp[l][s].flags;

      int tc = col + 160;
      ALLEGRO_FONT * f = mFont.pr8;

      if ((flags & PM_LIFT_NO_DRAW) && (!mLoop.level_editor_running)) col = 0;

      // legacy draw mode
      if (draw_mode == 1)
      {
         float xs = lr.w; // x size
         float ys = lr.h; // y size
         float ms = xs;    // min size
         if (ys < xs) ms = ys;
         int fb = 10;    // fade amount
         if (ms < 20) fb = ms/2;

         lr.draw_filled_rectangle(mColor.pc[col], -fb);                                // solid core
         for (int a=0; a<fb; a++)
            lr.draw_rounded_rectangle(4, 4, mColor.pc[col + ((9 - a)*16)], 2, -a );    // faded outer shell
         al_draw_text(f, mColor.pc[tc], lr.XCenter(), lr.YCenter() - 4, ALLEGRO_ALIGN_CENTRE, cur[l].lift_name);   // name
       }

      // plain filled rect
      if (draw_mode == 2)
      {
         lr.draw_filled_rounded_rectangle(4, 4, mColor.pc[col]);
         al_draw_text(f, mColor.pc[tc], lr.XCenter(), lr.YCenter() - 4, ALLEGRO_ALIGN_CENTRE, cur[l].lift_name);   // name
      }

      // plain rect
      if (draw_mode == 3)
      {
         lr.draw_rounded_rectangle(4, 4, mColor.pc[col], 1);
         al_draw_text(f, mColor.pc[tc], lr.XCenter(), lr.YCenter() - 4, ALLEGRO_ALIGN_CENTRE, cur[l].lift_name);   // name
      }


      // single block
      if (draw_mode == 10) mMiscFnx.fill_rect_with_1_tile(lr, cur[l].draw_mode_val1);

      // 3 block platform
      if (draw_mode == 11) mMiscFnx.fill_rect_with_3_tile_platform(lr, cur[l].draw_mode_val1);

      // 3 block column
      if (draw_mode == 12) mMiscFnx.fill_rect_with_3_tile_column(lr, cur[l].draw_mode_val1);

      // tileset
      if (draw_mode == 13) mMiscFnx.fill_rect_with_tileset(lr, cur[l].draw_mode_val1);

      // copy area from level

      if (draw_mode == 14) fill_rect_with_area_from_level(lr, cur[l].draw_mode_val1, cur[l].draw_mode_val2, cur[l].draw_mode_val3, cur[l].draw_mode_val4);



      if (mLoop.level_editor_running)
      {
         al_draw_textf(mFont.pixl, mColor.pc[15], (lr.x1+lr.x2)/2, lr.y1-20, ALLEGRO_ALIGN_CENTRE, "x:%-4.0f y:%-4.0f", cur[l].x, cur[l].y);
         al_draw_textf(mFont.pixl, mColor.pc[15], (lr.x1+lr.x2)/2, lr.y1-12, ALLEGRO_ALIGN_CENTRE, "w:%-4.0f h:%-4.0f", cur[l].w, cur[l].h);
      }
   }
}


void mwLift::draw_lifts()
{
   for (int l=0; l<NUM_LIFTS; l++)
      if (cur[l].active)
      {
         draw_lift_line(l);

         int flags = stp[l][cur[l].current_step].flags;

         if ((!(flags & PM_LIFT_NO_DRAW)) || (mLoop.level_editor_running))
         {
            int color = stp[l][cur[l].current_step].color;

            // make a rect with current lift position and size
            mwRect<float> lr = mwRect<float>::fromX1Y1WH(cur[l].x, cur[l].y, cur[l].w, cur[l].h);
            draw_lift(l, lr);

//            draw_lift(l, mwRect<float>::fromX1Y1WH(cur[l].x, cur[l].y, cur[l].w, cur[l].h));


            // outline frame if player is riding this lift
            int p = 0;
            // if (is_player_riding_lift(l,p))
            // {
            //    int pc = m_parent.mPlayer.syn[p].color;
            //    if (pc == color) pc = 127;
            //    lr.draw_rounded_rectangle(4, 4, mColor.pc[pc], 2);
            // }

            // show countdown timer precent bar
            if (cur[l].mode) // if in a reset mode
               if (!is_player_riding_lift(l, p)) // player not riding lift
                  if (!((cur[l].x == stp[l][0].x) && (cur[l].y == stp[l][0].y))) // if not in initial position
                  {
                     float lw = cur[l].w-10;
                     //float lh = cur[l].h-10;
                     float lh = 4;
                     if (cur[l].mode_reset_value == 0) cur[l].mode_reset_value = 1; // to prevent divide by zero
                     int percent = (100 * cur[l].mode_countdown_timer) / cur[l].mode_reset_value;
                     //mScreen.draw_percent_bar(lr.XCenter(), lr.y1+4, lw, lh, percent);
                     mScreen.draw_percent_bar(lr.XCenter(), lr.y1+2, lw, lh, percent);
                  }


            int cs = cur[l].current_step;
            if (!(stp[l][cs].flags & PM_LIFT_HIDE_LINES))
            {
               switch (cur[l].limit_type) // limit type
               {
                  case 2: // timer wait
                     if (cur[l].limit_counter > 0)
                        al_draw_textf(mFont.pr8, mColor.pc[color+64], lr.XCenter(), lr.y1 - 9, ALLEGRO_ALIGN_CENTRE, "%d", cur[l].limit_counter);
                  break;
                  case 3: // prox wait
                  {
                     int pd = cur[l].limit_counter; // prox dist
                     lr.draw_rectangle(mColor.pc[color+128], 1, pd-10);
                  }
                  break;
               }
            }
         }
      }  // end of iterate lifts
}

void mwLift::set_lift_xyinc(int l, int step)
{
   //  used when switching to a new move step;
   //  sets xinc, yinc, winc, hinc, and number of frames to complete

   float xlen = stp[l][step].x - cur[l].x;             // x length
   float ylen = stp[l][step].y - cur[l].y;             // y length
   float hy_dist = sqrt(pow(xlen, 2) + pow(ylen, 2));  // hypotenuse distance

   float wd = stp[l][step].w - cur[l].w;               // width dif
   float hd = stp[l][step].h - cur[l].h;               // height dif
   float hy_dif = sqrt(pow(wd, 2) + pow(hd, 2));       // hypotenuse dif

   float speed = (float) stp[l][step].val / 10;  // stored speed scaled by 10
   float move_time = 0; // default

   // no move
   if (hy_dist < 1)
   {
      cur[l].xinc = 0;
      cur[l].yinc = 0;
   }
   else
   {
      move_time = hy_dist / speed;                  // time = distance / speed
      cur[l].xinc = xlen / move_time;               // set xinc
      cur[l].yinc = ylen / move_time;               // set yinc
   }

   // no size change
   if (hy_dif < 1)
   {
      cur[l].winc = 0;
      cur[l].hinc = 0;
   }
   else
   {
      // if not set already by move
      if (move_time == 0) move_time = hy_dif / speed;  // time = dif / speed
      cur[l].winc = wd / move_time;
      cur[l].hinc = hd / move_time;
   }

   // just in case neither dist or size has set it
   if (move_time == 0) move_time = stp[l][step].val;   // use val as straight timer

   cur[l].current_step = step;
   cur[l].limit_counter = move_time;
   cur[l].limit_type = 1;
}














int mwLift::lift_check_prox(int l, int pd)
{
   // check if player is within lift proximity
   float bx1 = cur[l].x - pd - 10;
   float by1 = cur[l].y - pd - 10;
   float bx2 = cur[l].x + cur[l].w + pd - 10;
   float by2 = cur[l].y + cur[l].h + pd - 10;

   for (int p=0; p<NUM_PLAYERS; p++)
      if (m_parent.mPlayer.is_player_active_and_not_paused(p))
         if ((m_parent.mPlayer.syn[p].x > bx1) && (m_parent.mPlayer.syn[p].x < bx2) && (m_parent.mPlayer.syn[p].y > by1) && (m_parent.mPlayer.syn[p].y < by2)) return 1;
   return 0;
}


void mwLift::next_step(int l)
{
   // increment step with bounds check
   if (++cur[l].current_step > cur[l].num_steps - 1) cur[l].current_step = cur[l].num_steps -1;

   int s = cur[l].current_step;
   int step_type = stp[l][s].type; // step type
   int step_val  = stp[l][s].val;       // step val

   switch (step_type)
   {
      case 1: // move
         set_lift_xyinc(l, s);
      break;
      case 2: // wait time
         cur[l].limit_type = 2; // wait time
         cur[l].limit_counter = step_val;
      break;
      case 3: // wait prox
         cur[l].limit_type = 3; // wait prox
         cur[l].limit_counter = step_val;
      break;
      case 5: // wait trig
         cur[l].limit_type = 5; // wait trig
         cur[l].limit_counter = step_val;
      break;
      case 6: // send trig
         // set event
         mTriggerEvent.event[step_val] = 1;

         // recurse to immediately jump to next step
         next_step(l);

         // continuing on, if now in move step, do initial move
         if (stp[l][cur[l].current_step].type == PM_LIFT_STEP_TYPE_MOVE)
         {
            cur[l].x += cur[l].xinc;
            cur[l].y += cur[l].yinc;
            cur[l].w += cur[l].winc;
            cur[l].h += cur[l].hinc;
            --cur[l].limit_counter;
         }

      break;
      case 4: // end step
         if (step_val == 0) set_lift_xyinc(l, 0);   // move to step 0
         if (step_val == 1) set_lift_to_step(l, 0); // warp to step 0
         if (step_val == 2) cur[l].limit_type = 0;  // freeze here
      break;
   }
}









void mwLift::move_lifts(int ignore_prox)
{
   int p = 0;
   for (int l=0; l<NUM_LIFTS; l++)
      if (cur[l].active)
      {
         // find and clear all events this lift might send
         for (int s=0; s<cur[l].num_steps; s++)
            if (stp[l][s].type == PM_LIFT_STEP_TYPE_SEND_EVENT)  // only step type 6 - send trigger event
               mTriggerEvent.event[stp[l][s].val] = 0;

         int frozen = 0;
         // if (cur[l].mode == 1) // prox run and reset mode
         // {
         //    if (is_player_riding_lift(l,p)) cur[l].mode_countdown_timer = cur[l].mode_reset_value; // reset timer
         //    else
         //    {
         //       frozen = 1;
         //       if (--cur[l].mode_countdown_timer < 0)
         //       {
         //          cur[l].mode_countdown_timer = cur[l].mode_reset_value; // reset timer
         //          set_lift_to_step(l, 0);
         //       }
         //    }
         // }
         // if (cur[l].mode == 2) // prox reset mode
         // {
         //    if (is_player_riding_lift(l,p)) cur[l].mode_countdown_timer = cur[l].mode_reset_value; // reset timer
         //    else
         //    {
         //       if (--cur[l].mode_countdown_timer < 0)
         //       {
         //          cur[l].mode_countdown_timer = cur[l].mode_reset_value; // reset timer
         //          set_lift_to_step(l, 0);
         //       }
         //    }
         // }



         if (cur[l].mode) // reset mode ( 1 and 2)
         {
            if (is_player_riding_lift(l,p)) cur[l].mode_countdown_timer = cur[l].mode_reset_value; // reset timer
            else
            {
               // in mode 1, also freeze lift in place while timer runs down
               if (cur[l].mode == 1) frozen = 1; // prox run and reset mode

               if (--cur[l].mode_countdown_timer < 0)
               {
                  cur[l].mode_countdown_timer = cur[l].mode_reset_value; // reset timer
                  set_lift_to_step(l, 0);
               }
            }
         }



         if (!frozen)
         {
            // limits ----------------------------------------------------------------------
            switch (cur[l].limit_type) // limit type
            {
               case 1: // step type 1 - move and resize

                  cur[l].x += cur[l].xinc;
                  cur[l].y += cur[l].yinc;
                  cur[l].w += cur[l].winc;
                  cur[l].h += cur[l].hinc;

                  if (--cur[l].limit_counter < 0) // run down and check counter
                  {
                     // make sure lift is at exact position at the end of the move
                     int s = cur[l].current_step;
                     cur[l].x = stp[l][s].x;
                     cur[l].y = stp[l][s].y;
                     cur[l].w = stp[l][s].w;
                     cur[l].h = stp[l][s].h;

                     // zero incs
                     cur[l].xinc = 0;
                     cur[l].yinc = 0;
                     cur[l].winc = 0;
                     cur[l].hinc = 0;

                     next_step(l);
                  }
               break;
               case 2: // timer wait
                  if (--cur[l].limit_counter < 0) next_step(l);
               break;
               case 3: // prox wait
                  if (ignore_prox) next_step(l);
                  else if (lift_check_prox(l, cur[l].limit_counter)) next_step(l);
               break;
               case 5: // trigger wait
                  if (mTriggerEvent.event[cur[l].limit_counter]) next_step(l);
               break;

            }
         }
      }
}



void mwLift::fill_rect_with_area_from_level(mwRect<float> r, float x, float y, float w, float h)
{
   // what is my plan here?
   // it would be nice to arbitrarily change sizes and adapt the source area to the draw area

   // but very simply I can just draw one on the other
   // r.round();
   // r.set_clipping_rectangle();
   // al_draw_bitmap_region(mLevel.level_buffer, x, y, w, h, r.x1, r.y1, 0);
   // al_reset_clipping_rectangle();


   // this method only works if the lift area is not larger than the source area

   // get the level source on its own bitmap and covert black to alpha
   ALLEGRO_BITMAP * tmp = al_create_bitmap(w, h);
   al_set_target_bitmap(tmp);
   al_clear_to_color(al_map_rgba(0,0,0,0));
   al_draw_bitmap_region(m_parent.level_buffer, x, y, w, h,  0, 0, 0);
   al_convert_mask_to_alpha(tmp, al_map_rgb(0, 0, 0)) ;


   al_set_target_bitmap(m_parent.level_buffer);

   r.round();
   mwRect<float> tlq = mwRect<float>::fromX1Y1WH(r.x1,         r.y1,         r.w/2, r.h/2); // tl quarter
   mwRect<float> trq = mwRect<float>::fromX1Y1WH(r.XCenter(),  r.y1,         r.w/2, r.h/2); // tr quarter
   mwRect<float> blq = mwRect<float>::fromX1Y1WH(r.x1,         r.YCenter(),  r.w/2, r.h/2); // bl quarter
   mwRect<float> brq = mwRect<float>::fromX1Y1WH(r.XCenter(),  r.YCenter(),  r.w/2, r.h/2); // br quarter

   // top left quarter
   tlq.set_clipping_rectangle();
   al_draw_bitmap_region(tmp, 0,          0,             w/2, h/2,    tlq.x1,           tlq.y1,         0);

   // top right quarter
   trq.set_clipping_rectangle();
   al_draw_bitmap_region(tmp, w - trq.w,  0,             w/2, h/2,    trq.x2 - trq.w,   trq.y1,         0);

   // bottom left quarter
   blq.set_clipping_rectangle();
   al_draw_bitmap_region(tmp, 0,          h - blq.h,     w/2, h/2,    blq.x1,           blq.y2 - blq.h,  0);

   // bottom right quarter
   brq.set_clipping_rectangle();
   al_draw_bitmap_region(tmp, w - brq.w,  h - brq.h,     w/2, h/2,    brq.x2 - brq.w,   brq.y2 - brq.h,  0);

   al_reset_clipping_rectangle();
   al_destroy_bitmap(tmp);
}




