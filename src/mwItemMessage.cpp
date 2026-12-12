// mwItemMessage.cpp

#include "pm.h"
#include "mwLevel.h"
#include "mwFont.h"
#include "mwBitmap.h"
#include "mwWidget.h"
#include "mwColor.h"
#include "mwDisplay.h"
#include "mwLoop.h"
#include "mwMiscFnx.h"
#include "mwEventQueue.h"
#include "mwInput.h"
#include "mwTriggerEvent.h"
#include "mwLevelEditor.h"
#include "mwObjectViewer.h"





/*

how do messages get drawn?

-------------------------------------------
always on messages
-------------------------------------------
always on messages are drawn on the level background in:
void mwScreen::init_level_background()
{
// draw messages that are always on
   for (int i=0; i<500; i++)
      if ((mItem.item[i][0] == 10) && (mItem.item[i][2] & PM_ITEM_PMSG_SHOW_ALWAYS))
         mItem.draw_message(i, 2, 0, 0, 0, 0, NULL);
}

then they are skipped in the normal draw sequence

int mwItem::draw_pmsg(int i, int x, int y, int custom)
{
   // when to draw message
   if (custom == 0)
   {
      int draw = 0;

      // draw if timer running
      int timer_count=0, timer_val=0;
      mMiscFnx.get_int_3216(item[i][12], timer_count, timer_val);
      if (timer_count) draw = 1;

      // skip draw if always on (already drawn on level background)
      if (item[i][2] & PM_ITEM_PMSG_SHOW_ALWAYS) draw = 0;

      if (draw) draw_message(i, 0, 0, 0, 0, 0, NULL);
   }


-------------------------------------------
level statistics messages
-------------------------------------------

for special message:

// hijack for special stats messages
   int show_stats_msg = 0;
   if ((!strncmp(mItem.pmsgtext[i], "Level Statistics Overworld All",   30)) && (!custom)) show_stats_msg = 3;
   if ((!strncmp(mItem.pmsgtext[i], "Level Statistics Area:1",  23)) && (!custom))          show_stats_msg = 21;
   if ((!strncmp(mItem.pmsgtext[i], "Level Statistics Area:2",  23)) && (!custom))          show_stats_msg = 22;
   if ((!strncmp(mItem.pmsgtext[i], "Level Statistics Area:3",  23)) && (!custom))          show_stats_msg = 23;
   if ((!strncmp(mItem.pmsgtext[i], "Level Statistics Area:4",  23)) && (!custom))          show_stats_msg = 24;
   if ((!strncmp(mItem.pmsgtext[i], "Level Statistics Area:5",  23)) && (!custom))          show_stats_msg = 25;
   if ((!strncmp(mItem.pmsgtext[i], "Level Statistics Area:6",  23)) && (!custom))          show_stats_msg = 26;
   if ((!strncmp(mItem.pmsgtext[i], "Level Statistics Area:7",  23)) && (!custom))          show_stats_msg = 27;

   if (show_stats_msg) mLevel.show_level_stats(x1+w/2, y1, show_stats_msg);
   else
   {
      ... rest of the normal message draw

when calling the normal item draw, level stat messages are skipped:

void mwItem::draw_items()
{
   al_set_target_bitmap(mBitmap.level_buffer);
   for (int i=0; i<500; i++)
   {
      if ((item[i][0]) && (!((mItem.item[i][0] == 10) && (!strncmp(mItem.pmsgtext[i], "Level Statistics", 16))))) // skip drawing level stats message here, do it later
         draw_item(i, 0, 0, 0);
   }
}

in draw sequence, at the end, they are drawn

// this is drawn here to make sure it is on top
      if (setup_only) ds_add_names(i, "d-lsta", "level stats");
      else
      {
         for (int i=0; i<500; i++)
            if ((mItem.item[i][0] == 10) && (!strncmp(mItem.pmsgtext[i], "Level Statistics", 16)))
               mItem.draw_pmsg(i, mItem.item[i][4], mItem.item[i][5], 0);
          ds_add(i);
      }
*/



/*



---------------------------------------------------------------
-- 10 - PM_ITEM_TYPE_MESSAGE
---------------------------------------------------------------
item[][1] event trigger

item[][3] flags
#define PM_ITEM_MESSAGE_SHOW_ALWAYS   0b00000000000000001
#define PM_ITEM_MESSAGE_SHOW_SCROLL   0b00000000000000010
#define PM_ITEM_MESSAGE_FRAME0        0b00000000000001000
#define PM_ITEM_MESSAGE_FRAME1        0b00000000000010000
#define PM_ITEM_MESSAGE_FRAME2        0b00000000000100000
#define PM_ITEM_MESSAGE_FRAME4        0b00000000001000000
#define PM_ITEM_MESSAGE_FRAME12       0b00000000010000000

item[][4]  scroll x
item[][5]  scroll y

item[][6]  msg x
item[][7]  msg y
item[][8]  msg w
item[][9]  msg h

item[][12] timer count and val  (packed)
item[][13] text and frame color (packed)

*/





void mwItem::proc_pmsg_collision(int i)
{
   if (item[i][3] & PM_ITEM_MESSAGE_SHOW_SCROLL) proc_pmsg_reset_timer(i);
}


void mwItem::proc_pmsg_reset_timer(int i)
{
   int timer_count=0, timer_val=0;
   mMiscFnx.get_int_3216(item[i][12], timer_count, timer_val);
   timer_count = timer_val;
   mMiscFnx.set_int_3216(item[i][12], timer_count, timer_val);
}

void mwItem::proc_pmsg_countdown_timer(int i)
{
   int timer_count=0, timer_val=0;
   mMiscFnx.get_int_3216(item[i][12], timer_count, timer_val);
   if (timer_count > 0) timer_count--;
   mMiscFnx.set_int_3216(item[i][12], timer_count, timer_val);
}



void mwItem::proc_pmsg(int i)
{
   if (!(item[i][3] & PM_ITEM_MESSAGE_SHOW_ALWAYS)) // only if not show always
   {
      // count down the timer
      proc_pmsg_countdown_timer(i);

      // check for event trigger
      if ((item[i][1]) && (mTriggerEvent.event[item[i][1]])) proc_pmsg_reset_timer(i);
   }
}

typedef struct DRAW_CUSTOM_LINE_EXTRA
{
   int num_lines;
} DRAW_CUSTOM_LINE_EXTRA;

static bool draw_multiline_cb(int line_num, const char *line, int size, void *extra)
{
   DRAW_CUSTOM_LINE_EXTRA *s = (DRAW_CUSTOM_LINE_EXTRA *) extra;
   s->num_lines++;
   return 1;
}

int mwItem::draw_pmsg(int i, int x, int y, int custom)
{
   // when to draw scroll
   int show_scroll = 0;
   if (item[i][3] & PM_ITEM_MESSAGE_SHOW_SCROLL) show_scroll = 1;
   if (item[i][3] & PM_ITEM_MESSAGE_SHOW_ALWAYS) show_scroll = 0;
   if (mLoop.level_editor_running) show_scroll = 1;
   if (show_scroll) al_draw_bitmap(mBitmap.sprite[mBitmap.zz[0][36]], x, y, 0);



   // when to draw message
   int draw = 0;

   if (custom == 0)
   {

      // draw if timer running
      int timer_count=0, timer_val=0;
      mMiscFnx.get_int_3216(item[i][12], timer_count, timer_val);
      if (timer_count) draw = 1;

      // skip draw if always on (already drawn on level background)
      // this actually does the opposite of what it says
      if (item[i][3] & PM_ITEM_MESSAGE_SHOW_ALWAYS) draw = 1;

   }



   if (draw) draw_message(i, 0);


   return 1;
}

void mwItem::draw_message(int i, int custom, int xpos_c, int ypos, int cursor_pos, int cursor_blink, char *f)
{
   // make a copy of the string
   char pt[500];
   strcpy(pt, mMessageText.get_text(i).c_str());

   int x = item[i][6];
   int y = item[i][7];
   int w = item[i][8];
   int h = item[i][9];

   // hijack for special stats messages
   int show_stats_msg = 0;
   if (!custom)
   {
      if (!strncmp(pt, "Level Statistics Overworld All",   30)) show_stats_msg = 10;
      if (!strncmp(pt, "Level Statistics Area:1",          23)) show_stats_msg = 21;
      if (!strncmp(pt, "Level Statistics Area:2",          23)) show_stats_msg = 22;
      if (!strncmp(pt, "Level Statistics Area:3",          23)) show_stats_msg = 23;
      if (!strncmp(pt, "Level Statistics Area:4",          23)) show_stats_msg = 24;
      if (!strncmp(pt, "Level Statistics Area:5",          23)) show_stats_msg = 25;
      if (!strncmp(pt, "Level Statistics Area:6",          23)) show_stats_msg = 26;
      if (!strncmp(pt, "Level Statistics Area:7",          23)) show_stats_msg = 27;
      if (!strncmp(pt, "Level Statistics Area:8",          23)) show_stats_msg = 28;
      if (!strncmp(pt, "Level Statistics Area:9",          23)) show_stats_msg = 29;

   }
   if (show_stats_msg) mLevel.show_level_stats(x+w/2, y, show_stats_msg);
   else
   {
      bool draw_on_tmp_bitmap = 0;
      if (mLoop.level_editor_running) draw_on_tmp_bitmap = 1;
      // this is so that I can see how the text will actually look in the game
      // in the game they are drawn on level_buffer and sub pixel alignment is an issue
      // if I draw direct to the screen, I do not see it

      if (!draw_on_tmp_bitmap)
      {
         // set where we will draw
         if (custom == 1) al_set_target_backbuffer(mDisplay.display);
         else if (custom == 0) al_set_target_bitmap(m_parent.level_buffer);
         // if custom == 2 do not change target
      }


      if (custom == 1) // get custom x and y
      {
         x = xpos_c - w/2 - 8;
         y = ypos - 10;
      }

      // where will drawing take place?

      int dx1 = x;
      int dy1 = y;

      ALLEGRO_BITMAP * tmp;

      if (draw_on_tmp_bitmap)
      {
         tmp = al_create_bitmap(w, h);
         al_set_target_bitmap(tmp);
         al_clear_to_color(al_map_rgba(0,0,0,0));

         dx1 = 0;
         dy1 = 0;
      }
      int dx2 = dx1+w;
      int dy2 = dy1+h;

      // get text and frame colors
      int tc=0, fc=0;
      mMiscFnx.get_int_3216(item[i][13], tc, fc);

      // get frame width
      int frame_width = get_frame_size(i);
      if (frame_width == 0)
      {
         if (mLoop.level_editor_running) al_draw_rectangle(dx1, dy1, dx2, dy2, mColor.pc[15], 1);
      }
      else al_draw_filled_rectangle(dx1, dy1, dx2, dy2, mColor.pc[fc+13*16]);  // background

      if (frame_width == 1)
      {
         al_draw_rectangle(dx1, dy1, dx2, dy2, mColor.pc[fc], 1);
      }

      if (frame_width == 2)
      {
         for (int a=0; a<frame_width; a++)
            al_draw_rounded_rectangle(dx1+a, dy1+a, dx2-a, dy2-a, 4, 4, mColor.pc[fc+a*128], 1.5);
      }
      if (frame_width == 4)
      {
         for (int a=0; a<frame_width; a++)
            al_draw_rounded_rectangle(dx1+a, dy1+a, dx2-a, dy2-a, 4, 4, mColor.pc[fc+a*48], 1.5);
      }
      if (frame_width == 12)
      {
         for (int a=0; a<frame_width; a++)
            al_draw_rounded_rectangle(dx1+a, dy1+a, dx2-a, dy2-a, 6, 6, mColor.pc[fc+a*16], 1.5);
      }


      //al_draw_rounded_rectangle(x1+frame_width, y1+frame_width, x2-frame_width, y2-frame_width, 4, 4, mColor.pc[15], 1); // debug show inner frame



      // text editor
      if (custom == 1)
      {
         // get text from f
         if (strlen(f) > 0) strcpy(pt, f);
         else sprintf(pt, "<empty>");

         char msg[1024];

         // show cursor char
         sprintf(msg, "%c", pt[cursor_pos]);
         if (pt[cursor_pos] == 0)  sprintf(msg, "NULL");
         if (pt[cursor_pos] == 10) sprintf(msg, "LF");
         if (pt[cursor_pos] == 32) sprintf(msg, "SPACE");

         al_draw_textf(mFont.pr8, mColor.pc[15], dx1+w/2, dy2+2, ALLEGRO_ALIGN_CENTRE, "%d/%d/500 [%s] ", cursor_pos, (int) strlen(pt), msg);
   //      al_draw_textf(mFont.pr8, mColor.pc[15], xc+4, y1+2, ALLEGRO_ALIGN_CENTRE, "[%s] %d/%d/500", msg, cursor_pos, (int) strlen(pt));
   //      al_draw_textf(mFont.pr8, mColor.pc[15], x2-60, y2-9, 0, "[%s]", msg);
         //al_draw_textf(mFont.pr8, mColor.pc[15], xc+4, y1-20, ALLEGRO_ALIGN_CENTRE, "x:%d y:%d w:%d h:%d", x1, y1, w, h);
      }


      // figure out what line height to use so that text is justified vertically
      float line_height = 7.9; // initial line height
      int max_text_width = w - 16;

      // do_multiline callback to figure out number of lines that will be used
      DRAW_CUSTOM_LINE_EXTRA extra;
      extra.num_lines = 0;
      al_do_multiline_text(mFont.pr8, max_text_width, pt, draw_multiline_cb, (void *)&extra);

      float sp=0; // space between text_height and frame_height
      float text_height = 0;

      do
      {
         line_height+=0.1;
         text_height = extra.num_lines * line_height;
         sp = h - frame_width*2 - text_height;

      } while ((sp > 2) && (line_height < 100));

   //   al_draw_textf(mFont.pr8, mColor.pc[15], xc+4, y2+20, ALLEGRO_ALIGN_CENTRE, "lh:%2.1f nl:%d th:%2.1f", line_height, extra.num_lines, text_height);
   //   al_draw_textf(mFont.pr8, mColor.pc[15], xc+4, y2+28, ALLEGRO_ALIGN_CENTRE, "fh:%d fh-fw:%d sp:%2.1f", h, h - frame_width*2, sp);

      float y3 = dy1+frame_width+line_height/2-3.5;

      if (sp < 1)
      {
         sp = h - text_height;
         y3 = dy1+sp/2;
      }

      al_draw_multiline_text(mFont.pr8, mColor.pc[tc], dx1+w/2, y3, max_text_width, line_height, ALLEGRO_ALIGN_CENTRE, pt);

      if (cursor_blink)
      {
         int cursor_char = 127;

         // convert all printable char to blank non-printable spaces (can't use space because multiline text will break in new places)
         for (int a=0; a<(int)strlen(pt); a++)
            if ((pt[a] > 32) && (pt[a] < 126)) pt[a] = 96; // alternate space

         // check if cursor is on special char
         int cursor_on_special = 0;
         if ((pt[cursor_pos] == 10) || (pt[cursor_pos] == 32))
         {
            int dcp = cursor_pos;
            cursor_on_special = 1;
            while ( (dcp > 0) &&  ((pt[dcp] == 10) || (pt[dcp] == 32)) ) dcp--; // find previous non special char
            pt[dcp] = cursor_char;
         }
         else pt[cursor_pos] = cursor_char;

         al_draw_multiline_text(mFont.pr8, mColor.pc[10], dx1+w/2+cursor_on_special*8, y3, max_text_width, line_height,  ALLEGRO_ALIGN_CENTRE, pt);
      }

      // crosshairs for alignment
//      al_draw_line(x1, y1, x2, y2, mColor.pc[fc], 1);
//      al_draw_line(x1, y2, x2, y1, mColor.pc[fc], 1);
//      al_draw_line(x1+w/2, y1,     x1+w/2, y2,     mColor.pc[fc], 1);
//      al_draw_line(x1,     y1+h/2, x2,       y1+h/2, mColor.pc[fc], 1);


      if (draw_on_tmp_bitmap)
      {
         // set where we will draw
         if (custom == 1) al_set_target_backbuffer(mDisplay.display);
         else if (custom == 0) al_set_target_bitmap(m_parent.level_buffer);

         al_draw_bitmap(tmp, x, y, 0);
         al_destroy_bitmap(tmp);
      }
   }
}

















int mwItem::edit_pmsg_text(int c, int new_msg)
{
   int bts = 16;
   int char_count;
   int cursor_pos=0;
   int blink_count = 6;
   int blink_counter = 0;
   char f[1800];
   int quit = 0;

   int xa = mLevelEditor.mWM.mW[7].rect.x1;
   int xb = mLevelEditor.mWM.mW[7].rect.x2;

   int smx = (xa+xb)/2;  // x center
   int smy = mObjectViewer.pop_msg_viewer_pos;

   int bad=0;

   if (new_msg)
   {
      smy = 200;
      f[0] = (char)NULL;
      f[1] = (char)NULL;
      char_count = 1;

      mMessageText.set_text(c, f);


   }
   else
   {
//      strcpy(f, pmsgtext[c]);

      strcpy(f, mMessageText.get_text(c).c_str());


      char_count = strlen(f);
   }

   while (!quit)
   {
      al_set_target_backbuffer(mDisplay.display);

   //   printf("bc:%d\n", blink_counter);

      if (++blink_counter > blink_count) blink_counter = 0;
      if (blink_counter > (blink_count/2)) draw_message(c, 1, smx, smy, cursor_pos, 1, f); // show the message with cursor_pos
      else                                 draw_message(c, 1, smx, smy, cursor_pos, 0, f); // show the message without

      int by = smy-bts/2-2;
      int ey = by+-3*bts; // erase y1
      int by1 = ey;

      mWidget.mButton(    0, xa, xb,   1, by1, bts-2,    1, 2, 0, 1,   13, 0, 15, 0, 0, "Edit Message",   0);
      by1+=bts;
      if (mWidget.mButton(0, xa, xb,   1, by1, bts-2,    1, 2, 0, 1,   11, 0, 15, 0, 0, "OK",   0)) { quit = 1; bad = 0; }
      by1+=bts;
      if (mWidget.mButton(0, xa, xb,   1, by1, bts-2,    1, 2, 0, 1,   10, 0, 15, 0, 0, "Cancel",   0)) { quit = 1; bad = 1; }
      by1+=bts;


//      al_draw_filled_rectangle(xa, by1-30, xb, by1-10, mColor.pc[0]);
//      al_draw_rectangle(xa, by1-30, xb, by1-10, mColor.pc[15], 1);
//      al_draw_textf(mFont.pr8, mColor.pc[15], xa, by1-20, 0, "%d/%d %d", cursor_pos, char_count, strlen(f));

      mEventQueue.proc(1);

      if (mInput.key[ALLEGRO_KEY_HOME][0])  cursor_pos = 0;
      if (mInput.key[ALLEGRO_KEY_END][0])   cursor_pos = char_count;
      if (mInput.key[ALLEGRO_KEY_RIGHT][3])
      {
         if (mInput.SHFT() && mInput.CTRL())
         {
            while ((++cursor_pos < char_count) && (f[cursor_pos] != 10));  // find next LF
         }
         else if (mInput.SHFT())
         {
            while ((++cursor_pos < char_count) && (f[cursor_pos] != 32) && (f[cursor_pos] != 10));  // find next space or LF
         }
         else if (mInput.CTRL()) cursor_pos+=16;

         else cursor_pos++;
         if (cursor_pos > char_count) cursor_pos = char_count;          // make sure we are not past the end
      }

      if (mInput.key[ALLEGRO_KEY_LEFT][3])
      {
         while (mInput.key[ALLEGRO_KEY_LEFT][3]) mEventQueue.proc(1);    // wait for release

         if ((mInput.SHFT()) && (mInput.CTRL()))
         {
            while ((--cursor_pos > 0) && (f[cursor_pos] != 10));        // find next LF
         }
         else if (mInput.SHFT())
         {
            while ((--cursor_pos > 0) && (f[cursor_pos] != 32) && (f[cursor_pos] != 10)); // find next space or LF
         }
         else if (mInput.CTRL()) cursor_pos-=16;

         else cursor_pos--;
         if (cursor_pos < 0) cursor_pos = 0;                            // make sure we are not before the start
      }


      if (mInput.key[ALLEGRO_KEY_UP][3])                                // move up one line
      {
         int ocp = cursor_pos;                                          // get original position
         while ((--cursor_pos > 0) && (f[cursor_pos] != 10));           // find previous LF
         int mv = cursor_pos - ocp;                                     // how far did we move?
         while ((--cursor_pos > 0) && (f[cursor_pos] != 10));           // find previous LF
         cursor_pos -= mv;                                              // subtract move
         if (cursor_pos < 0) cursor_pos = 0;                            // make sure we are not before the start
      }
      if (mInput.key[ALLEGRO_KEY_DOWN][3])                              // move down one line
      {
         int ocp = cursor_pos;                                          // get original position
         while ((++cursor_pos < char_count) && (f[cursor_pos] != 10));  // find next LF
         int mv = cursor_pos - ocp;                                     // how far did we move?
         while ((++cursor_pos < char_count) && (f[cursor_pos] != 10));  // find next LF
         cursor_pos -= mv;                                              // subtract move
         if (cursor_pos > char_count) cursor_pos = char_count;          // make sure we are not past the end
      }
      if ((mInput.key[ALLEGRO_KEY_DELETE][0]) && (cursor_pos < char_count))
      {
         al_rest(0.02);
         for (int aa = cursor_pos; aa < char_count; aa++) f[aa]=f[aa+1];
         char_count--;
         f[char_count] = (char)NULL; // set last to NULL
      }
      if ((mInput.key[ALLEGRO_KEY_BACKSPACE][0]) && (cursor_pos > 0))
      {
         al_rest(0.02);
         cursor_pos--;
         for (int aa = cursor_pos; aa < char_count; aa++) f[aa]=f[aa+1];
         char_count--;
         f[char_count] = (char)NULL; // set last to NULL
      }
      if (mInput.key_pressed_ASCII)
      {
         al_rest(0.07);
         int k = mInput.key_pressed_ASCII;
         if (k == 13) k = 10; // replace CR with LF

         if ( (k == 10) || ((k>31) && (k<127))) // if alphanumeric
         {
            for (int aa = char_count; aa>=cursor_pos; aa--) f[aa+1]=f[aa]; // move over to make room
            f[cursor_pos] = k; // set char
            cursor_pos++;      // inc both
            char_count++;
            f[char_count] = (char)NULL; // set last to NULL
         }
      }
      if (mInput.key[ALLEGRO_KEY_ESCAPE][3])
      {
         quit = 1;
         bad = 1;
      }
      al_flip_display();
      al_draw_filled_rectangle(xa, ey, xb, ey+10*bts, mColor.pc[0]);
      al_rest(0.07);

   } // end of while (!quit)

   if (bad) return 0;
   else
   {
      mMessageText.set_text(c, f);
      return 1;
   }
}





int mwItem::get_frame_size(int num)
{
   int f = item[num][3];
   if (f & PM_ITEM_MESSAGE_FRAME0)  return 0;
   if (f & PM_ITEM_MESSAGE_FRAME1)  return 1;
   if (f & PM_ITEM_MESSAGE_FRAME2)  return 2;
   if (f & PM_ITEM_MESSAGE_FRAME4)  return 4;
   if (f & PM_ITEM_MESSAGE_FRAME12) return 12;
   return 0;
}


void mwItem::set_frame_size(int num, int frame_size)
{
   // clear all flags
   item[num][3] &= ~PM_ITEM_MESSAGE_FRAME0;
   item[num][3] &= ~PM_ITEM_MESSAGE_FRAME1;
   item[num][3] &= ~PM_ITEM_MESSAGE_FRAME2;
   item[num][3] &= ~PM_ITEM_MESSAGE_FRAME4;
   item[num][3] &= ~PM_ITEM_MESSAGE_FRAME12;

   if (frame_size == 0)  item[num][3] |= PM_ITEM_MESSAGE_FRAME0;
   if (frame_size == 1)  item[num][3] |= PM_ITEM_MESSAGE_FRAME1;
   if (frame_size == 2)  item[num][3] |= PM_ITEM_MESSAGE_FRAME2;
   if (frame_size == 4)  item[num][3] |= PM_ITEM_MESSAGE_FRAME4;
   if (frame_size == 12) item[num][3] |= PM_ITEM_MESSAGE_FRAME12;
}




