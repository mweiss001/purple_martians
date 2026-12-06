
// mwWidget.cpp

#include "pm.h"
#include "mwWidget.h"
#include "mwBitmapTools.h"
#include "mwFont.h"
#include "mwBitmap.h"
#include "mwColor.h"
#include "mwInput.h"
#include "mwEventQueue.h"
#include "mwHelp.h"
#include "mwLevel.h"


// wrapper to increment ya by bts
bool mwWidget::mButtonCustom(int xType, int xa, int xb, int &ya, int bts, int r, int backgroundType, int frameType, int textType, int bcol, int fcol, int tcol, int hcol, int highlight, int type, int &v1, int v2, int v3, int disable_input)
{
   bool res = mButtonCustom(xType, xa, xb, 1, ya, bts-2, r, backgroundType, frameType, textType, bcol, fcol, tcol, hcol, highlight, type, v1, v2, v3, disable_input);
   ya += bts;
   return res;
}

bool mwWidget::mButtonCustom(int xType, int xa, int xb, int yType, int ya, int yb, int r, int backgroundType, int frameType, int textType, int bcol, int fcol, int tcol, int hcol, int highlight, int type, int &v1, int v2, int v3, int disable_input)
{
   int x1, y1, x2, y2;
   xyHelper(xType, xa, xb, yType, ya, yb, "", x1, y1, x2, y2);

   // check if mouse is on button
   bool mouseOnButton = false;
   if ((!disable_input) && (mInput.mouse_x > x1) && (mInput.mouse_x < x2) && (mInput.mouse_y > y1) && (mInput.mouse_y < y2)) mouseOnButton = true;

   // if (backgroundType == 0) ; do nothing
   if (backgroundType == 1) al_draw_filled_rounded_rectangle(x1, y1, x2, y2, r, r, mColor.pc[bcol]); // solid color
   if (backgroundType == 2) draw_widget_area(x1, y1, x2, y2, bcol); // draw button frame

   // 0 = no frame
   // 1 = static
   // 2 = highlight with var
   // 3 = highlight with mouse
   // 4 = highlight with both
   if (frameType)
   {
      int c = fcol;
      if (highlight     && ((frameType == 2) || (frameType == 4))) c = hcol;
      if (mouseOnButton && ((frameType == 3) || (frameType == 4))) c = hcol;
      if (c != -1) al_draw_rounded_rectangle(x1, y1, x2, y2, r, r, mColor.pc[c], 1);
   }
   bool pressed = false;
   if (mouseOnButton && (mInput.mouse_b[1][0]))
   {
      while (mInput.mouse_b[1][0]) mEventQueue.proc(1); // wait for release
      pressed = true;
   }


   char msg[256];
   sprintf(msg, "%s", "");


   // object viewer common help button
   if (type == 57)
   {
      int o = v2; // object type
      int t = v1; // object sub type

      // get the object name
      char object_name[32];
      strcpy(object_name, "??"); // default if no name found
      if (o == 2) strcpy(object_name, mLevel.mItem.item_name[mLevel.mItem.item[t][0]]);
      if (o == 3) strcpy(object_name, mLevel.mEnemy.enemy_name[mLevel.mEnemy.Ei[t][0]][0]);
      if (o == 4) strcpy(object_name, "Lift");

      sprintf(msg, "%s Help", object_name);

      if (pressed)
      {
         sprintf(msg,"%s Viewer", object_name);
         mHelp.help(msg);
      }
   }


   if (type == 90) // orb trigger type
   {
      if (pressed)
      {
         if (mLevel.mItem.item[v1][3] & PM_ITEM_ORB_TRIG_TOUCH)
         {
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_ORB_TRIG_TOUCH; // clear flag
            mLevel.mItem.item[v1][3] |= PM_ITEM_ORB_TRIG_UP; // set flag
         }
         else if (mLevel.mItem.item[v1][3] & PM_ITEM_ORB_TRIG_UP)
         {
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_ORB_TRIG_UP; // clear flag
            mLevel.mItem.item[v1][3] |= PM_ITEM_ORB_TRIG_DOWN; // set flag
         }
         else if (mLevel.mItem.item[v1][3] & PM_ITEM_ORB_TRIG_DOWN)
         {
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_ORB_TRIG_DOWN;  // clear flag
            mLevel.mItem.item[v1][3] |= PM_ITEM_ORB_TRIG_SHOT; // set flag
         }
         else if (mLevel.mItem.item[v1][3] & PM_ITEM_ORB_TRIG_SHOT)
         {
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_ORB_TRIG_SHOT; // clear flag
            mLevel.mItem.item[v1][3] |= PM_ITEM_ORB_TRIG_TOUCH; // set flag
         }
      }

      sprintf(msg, "undef");

      if (mLevel.mItem.item[v1][3] & PM_ITEM_ORB_TRIG_TOUCH) sprintf(msg, "Trigger:Touch");
      if (mLevel.mItem.item[v1][3] & PM_ITEM_ORB_TRIG_UP)    sprintf(msg, "Trigger:Up");
      if (mLevel.mItem.item[v1][3] & PM_ITEM_ORB_TRIG_DOWN)  sprintf(msg, "Trigger:Down");
      if (mLevel.mItem.item[v1][3] & PM_ITEM_ORB_TRIG_SHOT)  sprintf(msg, "Trigger:Shot");

      // in case nothing matched
      if (strcmp(msg, "undef") == 0) mLevel.mItem.item[v1][3] = PM_ITEM_ORB_TRIG_TOUCH;

   }

   if (type == 94) // orb rotation
   {
      int rb = (mLevel.mItem.item[v1][3] & PM_ITEM_ORB_ROTB) >> 14;
      if (pressed) rb++;
      if ((rb < 0) || (rb > 3)) rb = 0;
      sprintf(msg, "Change Rotation");
      // set rb
      rb = rb << 14; // shift bits into place
      mLevel.mItem.item[v1][3] &= ~PM_ITEM_ORB_ROTB; // clear bits in target
      mLevel.mItem.item[v1][3] |= rb; // merge
   }

   if (type == 96) // damage draw rotation
   {
      // get rb
      int rb = (mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_ROTB) >> 14;
      if (pressed) rb++;
      if ((rb < 0) || (rb > 3)) rb = 0;
      sprintf(msg, "Draw Rotation:%d", rb);
      // set rb
      rb = rb << 14; // shift bits into place
      mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_ROTB; // clear bits in target
      mLevel.mItem.item[v1][3] |= rb; // merge
   }


   if (type == 310) // alter block 1, 2, 3, 4
   {
      int tn = mLevel.mItem.item[v1][v2] & PM_BTILE_TILENUM_MASK;
      sprintf(msg, "Block %d: %-4d", v3, tn);
      int tx1 = (x2+x1)/2+60;
      int ty1 = (y2+y1)/2-10;
      al_draw_filled_rectangle(tx1-1, ty1-1, tx1+22, ty1+22, mColor.Black);
      al_draw_bitmap(mBitmap.tile[tn], tx1, ty1, 0);
      if (pressed) mBitmapTools.select_bitmap_from_level(mLevel.mItem.item[v1][v2]);
      if (mouseOnButton)
      {
         int mpow_jnk = 0;
         mBitmapTools.draw_flags(x2+6, y1, mLevel.mItem.item[v1][v2], mpow_jnk, 0, 1, 1);
         while (mInput.CTRL())
         {
            mEventQueue.proc(1);
            al_flip_display();
            mBitmapTools.draw_flags(x2+6, y1, mLevel.mItem.item[v1][v2], mpow_jnk, 0, 1, 1);
         }
      }
   }


   if (type == 318) // block walker block
   {
      int tn = mLevel.mEnemy.Ei[v1][13] & PM_BTILE_TILENUM_MASK;
      sprintf(msg, "Block:%d", tn);
      int tx1 = (x2+x1)/2+60;
      int ty1 = (y2+y1)/2-10;
      al_draw_filled_rectangle(tx1-1, ty1-1, tx1+22, ty1+22, mColor.Black);
      al_draw_bitmap(mBitmap.tile[tn], tx1, ty1, 0);
      if (pressed) mBitmapTools.select_bitmap_from_level(mLevel.mEnemy.Ei[v1][13]);
      if (mouseOnButton)
      {
         int mpow_jnk = 0;
         mBitmapTools.draw_flags(x2+6, y1, mLevel.mEnemy.Ei[v1][13], mpow_jnk, 0, 1, 1);
         while (mInput.CTRL())
         {
            mEventQueue.proc(1);
            al_flip_display();
            mBitmapTools.draw_flags(x2+6, y1, mLevel.mEnemy.Ei[v1][13], mpow_jnk, 0, 1, 1);
         }
      }
   }


   if (type == 320) // lift draw set single block
   {
      int tn = mLevel.mLift.cur[v1].draw_mode_val1 & PM_BTILE_TILENUM_MASK;
      sprintf(msg, "Block:%d", tn);
      int tx1 = (x2+x1)/2+60;
      int ty1 = (y2+y1)/2-10;
      al_draw_filled_rectangle(tx1-1, ty1-1, tx1+22, ty1+22, mColor.Black);
      al_draw_bitmap(mBitmap.tile[tn], tx1, ty1, 0);

      int val = mLevel.mLift.cur[v1].draw_mode_val1;
      if (pressed) mBitmapTools.select_bitmap_from_level(val);
      mLevel.mLift.cur[v1].draw_mode_val1 = val;
   }

   if (type == 321) // lift draw set start block
   {
      int tn = mLevel.mLift.cur[v1].draw_mode_val1 & PM_BTILE_TILENUM_MASK;
      sprintf(msg, "Start Block:%d", tn);
      int tx1 = (x2+x1)/2+80;
      int ty1 = (y2+y1)/2-10;
      al_draw_filled_rectangle(tx1-1, ty1-1, tx1+61, ty1+21, mColor.pc[0]);
      al_draw_bitmap(mBitmap.tile[tn+0], tx1+0,  ty1, 0);
      al_draw_bitmap(mBitmap.tile[tn+1], tx1+20, ty1, 0);
      al_draw_bitmap(mBitmap.tile[tn+2], tx1+40, ty1, 0);

      int val = mLevel.mLift.cur[v1].draw_mode_val1;
      if (pressed) mBitmapTools.select_bitmap_from_level(val);
      mLevel.mLift.cur[v1].draw_mode_val1 = val;
   }


   if (type == 401) // Trigger Field X Lift Alignment
   {
      int C = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_XC;
      int F = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_XF;
      int L = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_XL;
      if (C) sprintf(msg, "Lift X Align:Center");
      else
      {
         if ((!F) && (!L)) sprintf(msg, "Lift X Align: Field x1 = Lift x1");
         if ((!F) &&  (L)) sprintf(msg, "Lift X Align: Field x1 = Lift x2");
         if ((F)  && (!L)) sprintf(msg, "Lift X Align: Field x2 = Lift x1");
         if ((F)  &&  (L)) sprintf(msg, "Lift X Align: Field x2 = Lift x2");
      }
      if (pressed)
      {
         int C = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_XC;
         int F = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_XF;
         int L = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_XL;
         if (C)    // 1 X X
         {  // set to 0 0 0
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_XC; // clear C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_XF; // clear F flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_XL; // clear L flag
         }
         else if ((!F) && (!L)) // 0 0 0
         {               // set to 0 0 1
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_XC; // clear C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_XF; // clear F flag
            mLevel.mItem.item[v1][3] |=  PM_ITEM_TRIGGER_LIFT_XL; // set   L flag
         }
         else if ((!F) && (L)) // 0 0 1
         {              // set to 0 1 0
            mLevel.mItem.item[v1][3] |=  PM_ITEM_TRIGGER_LIFT_XF; // set   F flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_XL; // clear L flag
         }
         else if ((F) && (!L)) // 0 1 0
         {              // set to 0 1 1
            mLevel.mItem.item[v1][3] |=  PM_ITEM_TRIGGER_LIFT_XF; // set   F flag
            mLevel.mItem.item[v1][3] |=  PM_ITEM_TRIGGER_LIFT_XL; // set   L flag
         }
         else if ((F) && (L))  // 0 1 1
         {              // set to 1 0 0
            mLevel.mItem.item[v1][3] |=  PM_ITEM_TRIGGER_LIFT_XC; // set   C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_XL; // clear L flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_XF; // clear F flag
         }
      }
   }

   if (type == 402) // Trigger Field Y Lift Alignment
   {
      int C = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_YC;
      int F = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_YF;
      int L = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_YL;
      if (C) sprintf(msg, "Lift Y Align:Center");
      else
      {
         if ((!F) && (!L)) sprintf(msg, "Lift Y Align: Field y1 = Lift y1");
         if ((!F) &&  (L)) sprintf(msg, "Lift Y Align: Field y1 = Lift y2");
         if ((F)  && (!L)) sprintf(msg, "Lift Y Align: Field y2 = Lift y1");
         if ((F)  &&  (L)) sprintf(msg, "Lift Y Align: Field y2 = Lift y2");
      }
      if (pressed)
      {
         int C = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_YC;
         int F = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_YF;
         int L = mLevel.mItem.item[v1][3] & PM_ITEM_TRIGGER_LIFT_YL;

         if (C)    // 1 X X
         {  // set to 0 0 0
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_YC; // clear C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_YF; // clear F flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_YL; // clear L flag
         }
         else if ((!F) && (!L)) // 0 0 0
         {               // set to 0 0 1
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_YC; // clear C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_YF; // clear F flag
            mLevel.mItem.item[v1][3] |=  PM_ITEM_TRIGGER_LIFT_YL; // set   L flag
         }
         else if ((!F) && (L)) // 0 0 1
         {              // set to 0 1 0
            mLevel.mItem.item[v1][3] |=  PM_ITEM_TRIGGER_LIFT_YF; // set   F flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_YL; // clear L flag
         }
         else if ((F) && (!L)) // 0 1 0
         {              // set to 0 1 1
            mLevel.mItem.item[v1][3] |=  PM_ITEM_TRIGGER_LIFT_YF; // set   F flag
            mLevel.mItem.item[v1][3] |=  PM_ITEM_TRIGGER_LIFT_YL; // set   L flag
         }
         else if ((F) && (L))  // 0 1 1
         {              // set to 1 0 0
            mLevel.mItem.item[v1][3] |=  PM_ITEM_TRIGGER_LIFT_YC; // set   C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_YL; // clear L flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_TRIGGER_LIFT_YF; // clear F flag
         }
      }
   }

   
   
   


   if (type == 411) // DAMAGE Field X Lift Alignment
   {
      int C = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_XC;
      int F = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_XF;
      int L = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_XL;

      if (C) sprintf(msg, "Lift X Align:Center");
      else
      {
         if ((!F) && (!L)) sprintf(msg, "Lift X Align: Field x1 = Lift x1");
         if ((!F) &&  (L)) sprintf(msg, "Lift X Align: Field x1 = Lift x2");
         if ((F)  && (!L)) sprintf(msg, "Lift X Align: Field x2 = Lift x1");
         if ((F)  &&  (L)) sprintf(msg, "Lift X Align: Field x2 = Lift x2");
      }
      if (pressed)
      {
         int C = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_XC;
         int F = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_XF;
         int L = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_XL;


         if (C)    // 1 X X
         {  // set to 0 0 0
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_XC; // clear C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_XF; // clear F flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_XL; // clear L flag
         }
         else if ((!F) && (!L)) // 0 0 0
         {               // set to 0 0 1
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_XC; // clear C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_XF; // clear F flag
            mLevel.mItem.item[v1][3] |=  PM_ITEM_DAMAGE_LIFT_XL; // set   L flag
         }
         else if ((!F) && (L)) // 0 0 1
         {              // set to 0 1 0
            mLevel.mItem.item[v1][3] |=  PM_ITEM_DAMAGE_LIFT_XF; // set   F flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_XL; // clear L flag
         }
         else if ((F) && (!L)) // 0 1 0
         {              // set to 0 1 1
            mLevel.mItem.item[v1][3] |=  PM_ITEM_DAMAGE_LIFT_XF; // set   F flag
            mLevel.mItem.item[v1][3] |=  PM_ITEM_DAMAGE_LIFT_XL; // set   L flag
         }
         else if ((F) && (L))  // 0 1 1
         {              // set to 1 0 0
            mLevel.mItem.item[v1][3] |=  PM_ITEM_DAMAGE_LIFT_XC; // set   C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_XL; // clear L flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_XF; // clear F flag
         }
      }
   }
   if (type == 412) // DAMAGE Field Y Lift Alignment
   {
      int C = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_YC;
      int F = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_YF;
      int L = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_YL;

      if (C) sprintf(msg, "Lift Y Align:Center");
      else
      {
         if ((!F) && (!L)) sprintf(msg, "Lift Y Align: Field y1 = Lift y1");
         if ((!F) &&  (L)) sprintf(msg, "Lift Y Align: Field y1 = Lift y2");
         if ((F)  && (!L)) sprintf(msg, "Lift Y Align: Field y2 = Lift y1");
         if ((F)  &&  (L)) sprintf(msg, "Lift Y Align: Field y2 = Lift y2");
      }
      if (pressed)
      {
         int C = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_YC;
         int F = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_YF;
         int L = mLevel.mItem.item[v1][3] & PM_ITEM_DAMAGE_LIFT_YL;

         if (C)    // 1 X X
         {  // set to 0 0 0
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_YC; // clear C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_YF; // clear F flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_YL; // clear L flag
         }
         else if ((!F) && (!L)) // 0 0 0
         {               // set to 0 0 1
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_YC; // clear C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_YF; // clear F flag
            mLevel.mItem.item[v1][3] |=  PM_ITEM_DAMAGE_LIFT_YL; // set   L flag
         }
         else if ((!F) && (L)) // 0 0 1
         {              // set to 0 1 0
            mLevel.mItem.item[v1][3] |=  PM_ITEM_DAMAGE_LIFT_YF; // set   F flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_YL; // clear L flag
         }
         else if ((F) && (!L)) // 0 1 0
         {              // set to 0 1 1
            mLevel.mItem.item[v1][3] |=  PM_ITEM_DAMAGE_LIFT_YF; // set   F flag
            mLevel.mItem.item[v1][3] |=  PM_ITEM_DAMAGE_LIFT_YL; // set   L flag
         }
         else if ((F) && (L))  // 0 1 1
         {              // set to 1 0 0
            mLevel.mItem.item[v1][3] |=  PM_ITEM_DAMAGE_LIFT_YC; // set   C flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_YL; // clear L flag
            mLevel.mItem.item[v1][3] &= ~PM_ITEM_DAMAGE_LIFT_YF; // clear F flag
         }
      }
   }


   if (type == 1010)
   {
      if (pressed) v1++;
      if ((v1 < 0) || (v1 > 3)) v1 = 0;
      if (v1 == 0) sprintf(msg,  "Player Display: Icon Only");
      if (v1 == 1) sprintf(msg,  "Player Display: Text Only");
      if (v1 == 2) sprintf(msg,  "Player Display: Icon + Text");
      if (v1 == 3) sprintf(msg,  "Player Display: Text + Icon");
   }

   if (type == 1011)
   {
      if (pressed) v1++;
      if ((v1 < 0) || (v1 > 3)) v1 = 0;
      if (v1 == 0) sprintf(msg,  "Enemy Display: Icon Only");
      if (v1 == 1) sprintf(msg,  "Enemy Display: Text Only");
      if (v1 == 2) sprintf(msg,  "Enemy Display: Icon + Text");
      if (v1 == 3) sprintf(msg,  "Enemy Display: Text + Icon");
   }

   if (type == 1012)
   {
      if (pressed) v1++;
      if ((v1 < 0) || (v1 > 3)) v1 = 0;
      if (v1 == 0) sprintf(msg,  "Item Display: Icon Only");
      if (v1 == 1) sprintf(msg,  "Item Display: Text Only");
      if (v1 == 2) sprintf(msg,  "Item Display: Icon + Text");
      if (v1 == 3) sprintf(msg,  "Item Display: Text + Icon");
   }

   if (type == 1013)
   {
      if (pressed) v1++;
      if ((v1 < 0) || (v1 > 3)) v1 = 0;
      if (v1 == 0) sprintf(msg,  "Health Display: Long Text");
      if (v1 == 1) sprintf(msg,  "Health Display: Short Text");
      if (v1 == 2) sprintf(msg,  "Health Display: Value Only");
      if (v1 == 3) sprintf(msg,  "Health Display: Percent Bar");
   }

   if (type == 1014)
   {
      if (pressed) v1++;
      if ((v1 < 0) || (v1 > 1)) v1 = 0;
      if (v1 == 0) sprintf(msg,  "Player Display: Short Text");
      if (v1 == 1) sprintf(msg,  "Player Display: Long Text");
   }

   if (type == 1017)
   {
      if (pressed) v1++;
      if ((v1 < 0) || (v1 > 2)) v1 = 0;
      if (v1 == 0) sprintf(msg,  "Never");
      if (v1 == 1) sprintf(msg,  "Remote Players Only");
      if (v1 == 2) sprintf(msg,  "Always");
   }


   if (type == 1313)
   {
      if (v2 == 5) sprintf(msg, "Main Shape");
      if (v2 == 6) sprintf(msg, "Seek Shape");
      int lx = (x2+x1)/2;
      int ly = (y2+y1)/2;
      al_draw_filled_rectangle(lx+48, ly-10, lx+72, ly+10, mColor.Black);
      al_draw_rotated_bitmap(mBitmap.sprite[mBitmap.zz[0][mLevel.mEnemy.Ei[v1][v2]]], 10, 10, lx+60, ly, mLevel.mEnemy.Ef[v1][14], 0);
      if (pressed)
      {
         int ans = mLevel.mEnemy.Ei[v1][v2];
         if (ans == 31) ans = 14;
         else
         {
            if (ans == 29) ans = 31;
            if (ans == 14) ans = 29;
         }
         mLevel.mEnemy.Ei[v1][v2] = ans;

         if (v2 == 5)
         {
            mLevel.mEnemy.Ei[v1][3] = ans;
            mLevel.mEnemy.Ei[v1][1] = mBitmap.zz[5][ans];
         }
      }
   }



   if (type == 1600)
   {
      if (pressed) v1++;
      if ((v1 < 1) || (v1 > 3)) v1 = 1;
      if (v1 == 1) sprintf(msg, "Both");
      if (v1 == 2) sprintf(msg, "Tile");
      if (v1 == 3) sprintf(msg, "Flag");
   }

   if (type == 1701)
   {
      if (pressed) v1++;
      if ((v1 < 0) || (v1 > 2)) v1 = 0;
      if (v1 == 0) sprintf(msg,  "X Centered");
      if (v1 == 1) sprintf(msg,  "X Left Justified");
      if (v1 == 2) sprintf(msg,  "X Right Justified");
   }

   if (type == 1702)
   {
      if (pressed) v1++;
      if ((v1 < 0) || (v1 > 2)) v1 = 0;
      if (v1 == 0) sprintf(msg,  "Y Centered");
      if (v1 == 1) sprintf(msg,  "Y Top Justified");
      if (v1 == 2) sprintf(msg,  "Y Bottom Justified");
   }


   if (type == 1800)
   {
      if (pressed) v1++;
      if ((v1 < 0) || (v1 > 2)) v1 = 0;
      if (v1 == 0) sprintf(msg,  "Rotate:None");
      if (v1 == 1) sprintf(msg,  "Rotate:Normal");
      if (v1 == 2) sprintf(msg,  "Rotate:180");
   }










   // 0 = no text
   // 1 = normal
   // 2 = highlight with var
   // 3 = highlight with mouse
   // 4 = highlight with both

   // text justify
   int tj = 0;
   if (textType > 20)
   {
      tj = 1;
      textType-=20;
   }

   if (textType)
   {
      int c = tcol;
      if (highlight     && ((textType == 2) || (textType == 4))) c = hcol;
      if (mouseOnButton && ((textType == 3) || (textType == 4))) c = hcol;
      draw_widget_text(x1, y1, x2, y2, c, tj, msg);
   }

   return pressed;
}

























// int16 overloads
bool mwWidget::mButtonPD(int xType, int xa, int xb, int &ya, int bts,  int r, int backgroundType, int bcol, int fcol, int hcol, int tcol, int text_just,  int type, int16_t &var, int disable_input)
{
   int var1 = var;
   bool ret = mButtonPD(xType, xa, xb, 1, ya, bts-2,  r, backgroundType, bcol, fcol, hcol, tcol, text_just,  type, var1, disable_input);
   var = var1;

   ya+= bts;
   return ret;
}

bool mwWidget::mButtonPD(int xType, int xa, int xb, int yType, int ya, int yb,  int r, int backgroundType, int bcol, int fcol, int hcol, int tcol, int text_just,  int type, int16_t &var, int disable_input)
{
   int var1 = var;
   bool ret = mButtonPD(xType, xa, xb, yType, ya, yb,  r, backgroundType, bcol, fcol, hcol, tcol, text_just,  type, var1, disable_input);
   var = var1;
   return ret;
}







// wrapper to increment ya by bts
bool mwWidget::mButtonPD(int xType, int xa, int xb, int &ya, int bts,  int r, int backgroundType, int bcol, int fcol, int hcol, int tcol, int text_just,  int type, int &var, int disable_input)
{
   bool ret = mButtonPD(xType, xa, xb, 1, ya, bts-2,  r, backgroundType, bcol, fcol, hcol, tcol, text_just,  type, var, disable_input);
   ya+= bts;
   return ret;
}

// calls mDropDown with predefined list
// returns true if changed
bool mwWidget::mButtonPD(int xType, int xa, int xb, int yType, int ya, int yb,  int r, int backgroundType, int bcol, int fcol, int hcol, int tcol, int text_just,  int type, int &var, int disable_input)
{
   std::vector<struct listItem> listItems;
   bool valid_type = 0;


   if (type == 7)
   {
      valid_type = 1;
      listItems =
      {
         {  0,    "Frame Size:0"  },
         {  1,    "Frame Size:1"  },
         {  2,    "Frame Size:2"  },
         {  4,    "Frame Size:4"  },
         {  12,   "Frame Size:12" }
      };
   }


   if (type == 92) // orb mode
   {
      valid_type = 1;
      listItems =
      {
         {  0,   "Mode:Toggle"  },
         {  1,   "Mode:Stick ON"  },
         {  2,   "Mode:Stick OFF"  },
         {  3,   "Mode:Timed ON"  },
         {  4,   "Mode:Timed OFF" }
      };
   }


   if (type == 100)
   {
      valid_type = 1;
      listItems =
      {
         {  0,  "Action:Random from v1 to v2"  },
         {  1,  "Action:Step from v1 to v2" },
         {  2,  "Action:Set all to v1" },
         {  3,  "Action:Set all from 1st obj" }
      };
   }


   if (type == 102) // key color
   {
      valid_type = 1;
      listItems =
      {
         {  1039,  "Color:Red"    },
         {  1040,  "Color:Green"  },
         {  1041,  "Color:Blue"   },
         {  1042,  "Color:Purple" }
      };

      int col = 0;
      if (var == 1039) col = 10;
      if (var == 1040) col = 11;
      if (var == 1041) col = 13;
      if (var == 1042) col = 8;
      bcol = fcol = hcol = col;
   }

   if (type == 160) // timer mode
   {
      valid_type = 1;
      listItems =
      {
         {  0,  "MODE:Free Run"  },
         {  1,  "MODE:Free Run After Trigger" },
         {  2,  "MODE:Run Only When Triggered" },
         {  3,  "MODE:Reset When Not Triggered" },
         {  4,  "MODE:Reset When Triggered" }
      };
   }




   if (type == 301) // block manip mode
   {
      valid_type = 1;
      listItems =
      {
         {  0,  "MODE:OFF"  },
         {  1,  "MODE:Set All To Block 1" },
         {  2,  "MODE:Set All Block 2 To Block 1" },
         {  3,  "MODE:Toggle Block 2 To Block 1" },
         {  5,  "MODE:Cycle 3 Blocks" },
         {  6,  "MODE:Cycle 4 Blocks" },
         {  7,  "MODE:Cycle 4 Blocks no loop" },
         {  4,  "MODE:Copy Area" }
      };
   }


   if (type == 402) // damage mode
   {
      valid_type = 1;
      listItems =
      {
         {  0,  "MODE:Always ON"  },
         {  1,  "MODE:Toggle" },
         {  2,  "MODE:ON Until Triggered" },
         {  3,  "MODE:OFF Until Triggered" }
      };
   }


   if (type == 403) // hider mode
   {
      valid_type = 1;
      listItems =
      {
         {  0,  "MODE:Always Show"              },
         {  1,  "MODE:Always Hide"              },
         {  2,  "MODE:Show Until Triggered"     },
         {  3,  "MODE:Hide Until Triggered"     },
         {  4,  "MODE:Toggle When Triggered"    },
         {  5,  "MODE:Show Only When Triggered" }
      };
   }

   if (type == 404) // damage draw type
   {
      valid_type = 1;
      listItems =
      {
         {  0,  "Draw Type:none"  },
         {  1,  "Draw Type:Red Rectangle" },
         {  2,  "Draw Type:Spikey Floor" },
         {  3,  "Draw Type:Lava" },
         {  4,  "Draw Type:Triangle Spikes" },
         {  5,  "Draw Type:Gold Spikes" },
         {  6,  "Draw Type:Silver White Spikes" },
         {  7,  "Draw Type:Silver Two Height Spikes" },
         {  8,  "Draw Type:Silver Bluish Spikes" },
         {  9,  "Draw Type:Silver Greenish Spikes" },
         {  10, "Draw Type:Mine" },

         {  11, "Draw Type:Wood Pole" },
         {  12, "Draw Type:Silver Cone" },
         {  13, "Draw Type:White Spear" },
         {  14, "Draw Type:Grey Cones" },
         {  15, "Draw Type:Wood Spear" },

         {  16, "Draw Type:Dual Wood Pole" },
         {  17, "Draw Type:Dual Silver Cone" },
         {  18, "Draw Type:Dual White Spear" },
         {  19, "Draw Type:Dual Grey Cones" },
         {  20, "Draw Type:Dual Wood Spear" }

      };
   }






   if (type == 405) // gate draw mode
   {
      valid_type = 1;
      listItems =
      {
         {  0,  "Draw Mode:Legacy"  },
         {  1,  "Draw Mode:Gold Colored Door" },
         {  2,  "Draw Mode:Wooden Door" },
         {  3,  "Draw Mode:Metal Door" },
         {  4,  "Draw Mode:Portcullis" }
      };
   }


















   if (type == 500) // lift mode
   {
      valid_type = 1;
      listItems =
      {
         {  0,  "Mode:Normal"  },
         {  1,  "Mode:Prox Run and Reset" },
         {  2,  "Mode:Prox Reset" }
      };
   }

   if (type == 504) // lift draw mode
   {
      valid_type = 1;
      listItems =
      {
         {  0,   "Draw Mode:Hidden"  },
         {  1,   "Draw Mode:Legacy" },
         {  2,   "Draw Mode:Plain Filled Rect" },
         {  3,   "Draw Mode:Plain Rect" },
         {  10,  "Draw Mode:Single Block" },
         {  11,  "Draw Mode:3 Block Platform" },
         {  12,  "Draw Mode:3 Block Column" },
         {  13,  "Draw Mode:Tileset" },
         {  14,  "Draw Mode:Copy Level Area" }

      };
   }

   if (type == 505) // lift end step mode
   {
      valid_type = 1;
      listItems =
      {
         {  0,   "Loop to Start"  },
         {  1,   "Warp to Start" },
         {  2,   "Freeze Here" }
      };
   }

   if (type == 1021)
   {
      valid_type = 1;
      listItems =
      {
         {  0,    "Stationary"  },
         {  1,    "Fall" }
      };
   }


   if (type == 1022)
   {
      valid_type = 1;
      listItems =
      {
         {  0,    "Stationary"  },
         {  1,    "Fall" },
         {  -1,   "Carry" },
         {  -2,   "Carry Through Door" }
      };
   }

   if (type == 1023)
   {
      valid_type = 1;
      listItems =
      {
         {  0,    "Stationary"  },
         {  1,    "Fall" },
         {  -2,   "Ride Through Door" }
      };
   }

   if (type == 1050)
   {
      valid_type = 1;
      listItems =
      {
         {  0,    "Enter Immediate"  },
         {  1,    "Enter with <UP>"  },
         {  2,    "Enter with <DOWN>"  }
      };
   }


   if (type == 1051)
   {
      valid_type = 1;
      listItems =
      {
         {  0,    "Exit link:Never Show"  },
         {  1,    "Exit link:Always Show"  },
         {  2,    "Exit link:When Touched"  }
      };
   }


   if (type == 1052)
   {
      valid_type = 1;
      listItems =
      {
         {  0,    "Draw Type:Hidden"  },
         {  1,    "Draw Type:Door"  },
         {  2,    "Draw Type:Warp"  },
         {  3,    "Draw Type:Portal"  }
      };
   }

   if (type == 1078)
   {
      valid_type = 1;
      listItems =
      {
         {  0,    "Start Mode:Default"  },
         {  1,    "Team Start"  },
         {  2,    "Checkpoint Common"  },
         {  3,    "Checkpoint Individual"  }
      };
   }

   if (type == 1081)
   {
      valid_type = 1;
      listItems =
      {
         {  0,    "Draw Boxes:None"  },
         {  1,    "Draw Boxes:Source Only"  },
         {  2,    "Draw Boxes:Destination Only"  },
         {  3,    "Draw Boxes:Both"  }
      };
   }

   if (type == 1082)
   {
      valid_type = 1;
      listItems =
      {
         {  0,    "Draw Mode:Hidden"  },
         {  1,    "Draw Mode:Static Shape"  },
         {  2,    "Draw Mode:Static Animation"  },
         {  3,    "Draw Mode:Follow Event Timer"  }
      };
   }

   if (valid_type) return mDropDown(xType, xa, xb, yType, ya, yb,  r, text_just, backgroundType, bcol, fcol, hcol, listItems, var, disable_input);
   return 0;
}


