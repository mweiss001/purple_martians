// mwHelp.cpp

#include "pm.h"
#include "mwHelp.h"
#include "mwMiscFnx.h"
#include "mwLogo.h"
#include "mwDisplay.h"
#include "mwFont.h"
#include "mwBitmap.h"
#include "mwColor.h"
#include "mwInput.h"
#include "mwEventQueue.h"
#include "mwLevel.h"
#include "mwLoop.h"
#include "mwScreen.h"

#include <iostream>
#include <fstream>

mwHelp mHelp;

void mwHelp::load_help()
{
   char msg[1024];
   line_count = 0;

   // --------------------------------------------------------
   // open file and read all lines into: help_string[line]
   // --------------------------------------------------------

   char filename[100] = "help/pmhelp.txt";
   std::ifstream file(filename);

   if (!file.is_open())
   {
      sprintf(msg, "Failed to load help file from %s\n", filename);
      mInput.m_err(msg);
      return;
   }

   // Read line by line until EOF or MAX_LINES is reached
   while (line_count < PM_HELP_MAX_LINES && file.getline(help_string[line_count], PM_HELP_MAX_LINE_LENGTH)) line_count++;

   // Handle edge case where a line exceeds MAX_LEN - 1 characters
   if (file.fail() && !file.eof())
   {
      sprintf(msg, "Warning: Stopped reading %s because line %d exceeded %d characters\n", filename, line_count, PM_HELP_MAX_LINE_LENGTH);
      mInput.m_err(msg);
      return;
   }

   file.close();

   // --------------------------------------------------------
   // fill section_name[60][80], section_first_lines[60] and num_sections
   // --------------------------------------------------------

   num_sections = 0;
   for (int l=0; l<line_count; l++)
      if (strncmp(help_string[l], "<section>", 9) == 0)
      {
         mMiscFnx.chop_first_x_char(help_string[l], 9);        // chop first 9 char to get only section name
         strcpy(section_names[num_sections], help_string[l]);  // add name to section_name[][]
         section_first_lines[num_sections] = l;                // add line number to section_first_lines[60]
         sprintf(help_string[l], "<section>%02d - %s",  num_sections, section_names[num_sections]); // put section name back, but now with section number
         num_sections++;
      }

   // ----------------------------------------------------------
   // add table of contents with section headings to help_string
   // ----------------------------------------------------------
   int toc_size = num_sections * 2;  // size of toc to insert
   line_count += toc_size;

   int sl = 42;                      // line position to insert toc at

   // slide all down
   for(int x=line_count; x > (sl-1+toc_size); x--)
      strcpy(help_string[x], help_string[x-toc_size]);

   for (int c=0; c<num_sections; c++)
   {
      if (c > 1) section_first_lines[c] += toc_size;  // offset section first line numbers for section after toc
      sprintf(help_string[sl+c*2], "<l15>              %02d ---- %s",  c, section_names[c]);
      strcpy(help_string[sl+c*2+1], ""); // blank line in between
   }


}

void mwHelp::help(const char *topic)
{
   mLoop.help_screens_running = 1;

   load_help();

   int warp_anim = 0;
   int portal_anim = 0;

   int line = 0;

   char buff2[200];
   char msg[200];


   help_bitmap_reload = 1;


   ALLEGRO_BITMAP * hlift = NULL;
   ALLEGRO_BITMAP * sta1 = NULL;
   ALLEGRO_BITMAP * sta2 = NULL;
   ALLEGRO_BITMAP * sta3 = NULL;
   ALLEGRO_BITMAP * sta4 = NULL;
   ALLEGRO_BITMAP * sta5 = NULL;
   ALLEGRO_BITMAP * sel1 = NULL;
   ALLEGRO_BITMAP * sel2 = NULL;
   ALLEGRO_BITMAP * sel3 = NULL;
   ALLEGRO_BITMAP * sel4 = NULL;
   ALLEGRO_BITMAP * eds1 = NULL;
   ALLEGRO_BITMAP * flt1 = NULL;
   ALLEGRO_BITMAP * ged1 = NULL;
   ALLEGRO_BITMAP * tih1 = NULL;
   ALLEGRO_BITMAP * tih2 = NULL;
   ALLEGRO_BITMAP * tih3 = NULL;
   ALLEGRO_BITMAP * tih4 = NULL;
   ALLEGRO_BITMAP * tih5 = NULL;
   ALLEGRO_BITMAP * tih6 = NULL;
   ALLEGRO_BITMAP * tih7 = NULL;
   ALLEGRO_BITMAP * tih8 = NULL;
   ALLEGRO_BITMAP * tih9 = NULL;
   ALLEGRO_BITMAP * tiha = NULL;
   ALLEGRO_BITMAP * tihb = NULL;
   ALLEGRO_BITMAP * tihc = NULL;
   ALLEGRO_BITMAP * tihd = NULL;
   ALLEGRO_BITMAP * tihe = NULL;
   ALLEGRO_BITMAP * tihf = NULL;
   ALLEGRO_BITMAP * tihg = NULL;
   ALLEGRO_BITMAP * tihh = NULL;

   int fc =    8;   // frame color
   int ftc =   15;  // frame text color
   int sc =   fc;    // section divider color
   int stc =  ftc;   // section divider text color

   // set section from parameter 'topic'
   if (strlen(topic) > 1)
      for (int c=0; c<num_sections; c++)
         if (strncmp(section_names[c], topic, strlen(topic)) == 0)
            line = section_first_lines[c];


   int got_num =0;
   int quit = 0;
   int last_pos;


   while (!quit)
   {

      if (help_bitmap_reload)
      {
         help_bitmap_reload = 0;
         al_destroy_bitmap(hlift);  hlift = al_load_bitmap("help/lift.png");
         al_destroy_bitmap(sta1);  sta1 = al_load_bitmap("help/sta1.png");
         al_destroy_bitmap(sta2);  sta2 = al_load_bitmap("help/sta2.png");
         al_destroy_bitmap(sta3);  sta3 = al_load_bitmap("help/sta3.png");
         al_destroy_bitmap(sta4);  sta4 = al_load_bitmap("help/sta4.png");
         al_destroy_bitmap(sta5);  sta5 = al_load_bitmap("help/sta5.png");
         al_destroy_bitmap(sel1);  sel1 = al_load_bitmap("help/sel1.png");
         al_destroy_bitmap(sel2);  sel2 = al_load_bitmap("help/sel2.png");
         al_destroy_bitmap(sel3);  sel3 = al_load_bitmap("help/sel3.png");
         al_destroy_bitmap(sel4);  sel4 = al_load_bitmap("help/sel4.png");
         al_destroy_bitmap(eds1);  eds1 = al_load_bitmap("help/eds1.png");
         al_destroy_bitmap(flt1);  flt1 = al_load_bitmap("help/flt1.png");
         al_destroy_bitmap(ged1);  ged1 = al_load_bitmap("help/ged1.png");
         al_destroy_bitmap(tih1);  tih1 = al_load_bitmap("help/tih1.png");
         al_destroy_bitmap(tih2);  tih2 = al_load_bitmap("help/tih2.png");
         al_destroy_bitmap(tih3);  tih3 = al_load_bitmap("help/tih3.png");
         al_destroy_bitmap(tih4);  tih4 = al_load_bitmap("help/tih4.png");
         al_destroy_bitmap(tih5);  tih5 = al_load_bitmap("help/tih5.png");
         al_destroy_bitmap(tih6);  tih6 = al_load_bitmap("help/tih6.png");
         al_destroy_bitmap(tih7);  tih7 = al_load_bitmap("help/tih7.png");
         al_destroy_bitmap(tih8);  tih8 = al_load_bitmap("help/tih8.png");
         al_destroy_bitmap(tih9);  tih9 = al_load_bitmap("help/tih9.png");
         al_destroy_bitmap(tiha);  tiha = al_load_bitmap("help/tiha.png");
         al_destroy_bitmap(tihb);  tihb = al_load_bitmap("help/tihb.png");
         al_destroy_bitmap(tihc);  tihc = al_load_bitmap("help/tihc.png");
         al_destroy_bitmap(tihd);  tihd = al_load_bitmap("help/tihd.png");
         al_destroy_bitmap(tihe);  tihe = al_load_bitmap("help/tihe.png");
         al_destroy_bitmap(tihf);  tihf = al_load_bitmap("help/tihf.png");
         al_destroy_bitmap(tihg);  tihg = al_load_bitmap("help/tihg.png");
         al_destroy_bitmap(tihh);  tihh = al_load_bitmap("help/tihh.png");

      }

      al_set_target_backbuffer(mDisplay.display);
      al_clear_to_color(al_map_rgb(0,0,0));


      int line_height = 8;

      int dx = mDisplay.SCREEN_W/2 - 320;
      int lpp = (mDisplay.SCREEN_H - 40) / line_height;   // lines per page

      last_pos = line_count - lpp - 2;

      for (int x=0; x<16; x++)
         al_draw_rectangle(dx+x, x, dx+639-x, mDisplay.SCREEN_H-1-x, mColor.pc[fc+(x*16)], 1);

      al_draw_text(mFont.pr8, mColor.pc[ftc], dx+320,                                       2, ALLEGRO_ALIGN_CENTRE, "Purple Martians Help");
      al_draw_text(mFont.pr8, mColor.pc[ftc], dx+16,                                        2, 0,                    "<UP><DOWN>");
      al_draw_text(mFont.pr8, mColor.pc[ftc], dx+640-(11*line_height)-16,                   2, 0,                    "<ESC>-quits");
      al_draw_text(mFont.pr8, mColor.pc[ftc], dx+16,                      mDisplay.SCREEN_H-9, 0,                    "<PAGEUP><PAGEDOWN>");
      al_draw_text(mFont.pr8, mColor.pc[ftc], dx+640-(11*line_height)-16, mDisplay.SCREEN_H-9, 0,                    "<HOME><END>");


      int sy = 12-line_height; // running ypos initial val

      for (int c=0; c<lpp; c++) // cycle lines
      {
         int xindent = 0;                         // start at xindent = 0
         int just = 0;                            // default just = left
         int color = 15;                          // default regular color unless changed
         sprintf(msg, "%s", help_string[line+c]); // put line to process in msg

         int processed_tag_this_time_through;
         int nexttag = 0;
         while (nexttag != -1)
         {
            processed_tag_this_time_through = 0;

            int tay = 0; // text align for lining up with bitmaps

            sy += line_height; // running ypos

            int sy = 12 + (c*line_height);    // shape draw y position
            int sx = 20 + xindent;  // shape draw x pos left just
            int sxc = (640/2) - 10; // shape draw x pos centered

            if (strncmp(msg, "<title>", 7) == 0) // show title
            {
                mScreen.draw_title(dx+sxc+10, sy+8, 360, 48, 8);
                msg[0]= 0;
            }
            if (strncmp(msg, "<section>", 9) == 0) // <section> "txt" - make a new section with "txt"
            {
               mMiscFnx.chop_first_x_char(msg, 9);
               for (int i=0; i<16; i++)
               {
                  al_draw_line(dx+i, sy+16+i, dx+639-i, sy+16+i, mColor.pc[sc+(i*16)], 1 );
                  al_draw_line(dx+i, sy+16-i, dx+639-i, sy+16-i, mColor.pc[sc+(i*16)], 1 );
               }
               al_draw_text(mFont.pr8, mColor.pc[stc], dx+320, 12+sy,  ALLEGRO_ALIGN_CENTER, msg);
               msg[0]= 0;
            }
            if (strncmp(msg, "<end of file>", 13) == 0)
            {
               c = lpp;   // end the cycle lines loop to prevent drawing unitialized lines
               msg[0]= 0;
            }

            if (strncmp(msg, "<lift>", 6) == 0)  { al_draw_bitmap(hlift, dx+sxc-30, sy, 0);  msg[0]= 0; }

            // status window
            if (strncmp(msg, "<sta1>", 6) == 0)  { al_draw_bitmap(sta1, dx+sxc-160, sy, 0 ); msg[0]= 0; }
            if (strncmp(msg, "<sta2>", 6) == 0)  { al_draw_bitmap(sta2, dx+sx, sy+1, 0 );    msg[0]= 0; }
            if (strncmp(msg, "<sta3>", 6) == 0)  { al_draw_bitmap(sta3, dx+sx, sy+1, 0 );    msg[0]= 0; }
            if (strncmp(msg, "<sta4>", 6) == 0)  { al_draw_bitmap(sta4, dx+sx, sy+2, 0 );    msg[0]= 0; }
            if (strncmp(msg, "<sta5>", 6) == 0)  { al_draw_bitmap(sta5, dx+sx, sy+2, 0 );    msg[0]= 0; }

            // selection window
            if (strncmp(msg, "<sel1>", 6) == 0)  { al_draw_bitmap(sel1, dx+sxc-160, sy, 0 ); msg[0]= 0; }
            if (strncmp(msg, "<sel2>", 6) == 0)  { al_draw_bitmap(sel2, dx+sx, sy+1, 0 );      msg[0]= 0; }
            if (strncmp(msg, "<sel3>", 6) == 0)  { al_draw_bitmap(sel3, dx+sx, sy+2, 0 );      msg[0]= 0; }
            if (strncmp(msg, "<sel4>", 6) == 0)  { al_draw_bitmap(sel4, dx+sx, sy+2, 0 );      msg[0]= 0; }

            // edit selection
            if (strncmp(msg, "<eds1>", 6) == 0)  { al_draw_bitmap(eds1, dx+sxc-160, sy, 0 );   msg[0]= 0; }

            // filters
            if (strncmp(msg, "<flt1>", 6) == 0)  { al_draw_bitmap(flt1, dx+sx, sy+2, 0 );      msg[0]= 0; }

            // group edit
            if (strncmp(msg, "<ged1>", 6) == 0)  { al_draw_bitmap(ged1, dx+sx, sy+2, 0 );      msg[0]= 0; }


            // tile helper
            if (strncmp(msg, "<tih1>", 6) == 0)  { al_draw_bitmap(tih1, dx+sxc-160, sy, 0 );   msg[0]= 0; }
            if (strncmp(msg, "<tih2>", 6) == 0)  { al_draw_bitmap(tih2, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tih3>", 6) == 0)  { al_draw_bitmap(tih3, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tih4>", 6) == 0)  { al_draw_bitmap(tih4, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tih5>", 6) == 0)  { al_draw_bitmap(tih5, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tih6>", 6) == 0)  { al_draw_bitmap(tih6, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tih7>", 6) == 0)  { al_draw_bitmap(tih7, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tih8>", 6) == 0)  { al_draw_bitmap(tih8, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tih9>", 6) == 0)  { al_draw_bitmap(tih9, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tiha>", 6) == 0)  { al_draw_bitmap(tiha, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tihb>", 6) == 0)  { al_draw_bitmap(tihb, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tihc>", 6) == 0)  { al_draw_bitmap(tihc, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tihd>", 6) == 0)  { al_draw_bitmap(tihd, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tihe>", 6) == 0)  { al_draw_bitmap(tihe, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tihf>", 6) == 0)  { al_draw_bitmap(tihf, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tihg>", 6) == 0)  { al_draw_bitmap(tihg, dx+sx, sy, 0 );        msg[0]= 0; }
            if (strncmp(msg, "<tihh>", 6) == 0)  { al_draw_bitmap(tihh, dx+sx, sy, 0 );        msg[0]= 0; }


            if (strncmp(msg, "<mdw1>", 6) == 0) // show mdw logo
            {
               float sc = .25;
               int xo = (int)(200 * sc)+16;
               mLogo.mdw_an(dx+320 + sxc-xo, sy+50, sc);
               mLogo.mdw_an(dx+320 - sxc+xo, sy+50, sc);
               msg[0]= 0;
            }
            if (strncmp(msg, "<ac", 3) == 0) // <acxxx> show animation sequence (centered)
            {
                buff2[0] = msg[3];
                buff2[1] = msg[4];
                buff2[2] = msg[5];
                buff2[3] = 0;
                int ans = mBitmap.zz[0][atoi(buff2)];
                al_draw_bitmap(mBitmap.sprite[ans], dx+sxc, sy, 0 );
                msg[0]= 0;
            }

            if (strncmp(msg, "<ab", 3) == 0) // <axx> show animation sequence (left just) // for block tiles instead of tiles
            {
                processed_tag_this_time_through = 1;
                buff2[0] = msg[3];
                buff2[1] = msg[4];
                buff2[2] = 0;
                //printf("s:'%s' i:%d\n", buff2, atoi(buff2));
                int ans = mBitmap.zz[0][atoi(buff2)];
                al_draw_bitmap(mBitmap.tile[ans], dx+sx, sy, 0 );
                mMiscFnx.chop_first_x_char(msg, 6);
                xindent +=24;
            }
            else if (strncmp(msg, "<a", 2) == 0) // <axx> show animation sequence (left just)
            {
                processed_tag_this_time_through = 1;
                buff2[0] = msg[2];
                buff2[1] = msg[3];
                buff2[2] = 0;
                int ans = mBitmap.zz[0][atoi(buff2)];
                al_draw_bitmap(mBitmap.sprite[ans], dx+sx, sy, 0 );

                mMiscFnx.chop_first_x_char(msg, 5);
                xindent +=24;
            }

            if (strncmp(msg, "<d1>", 4) == 0) // <d1> warp
            {
               processed_tag_this_time_through = 1;
               mLevel.mItem.draw_door_tile(dx+sx, sy, PM_ITEM_DOOR_DRAW_WARP, 8, warp_anim, 1, 0);
               mMiscFnx.chop_first_x_char(msg, 4);
               xindent +=24;
            }
            if (strncmp(msg, "<d2>", 4) == 0) // <d2> portal
            {
               processed_tag_this_time_through = 1;
               mLevel.mItem.draw_door_tile(dx+sx, sy, PM_ITEM_DOOR_DRAW_PORTAL, 9, portal_anim, .5, 0);
               mMiscFnx.chop_first_x_char(msg, 4);
               xindent +=24;
            }



            if (strncmp(msg, "<hb", 3) == 0) // <hb> show centered health bar
            {
                buff2[0] = msg[3];
                buff2[1] = msg[4];
                buff2[2] = msg[5];
                buff2[3] = 0;
                int health = atoi(buff2);
                mScreen.draw_percent_bar(dx+sxc+10, sy, 88, 10, health);
                al_draw_textf(mFont.pr8, mColor.pc[14], dx+sxc+10, sy+2, ALLEGRO_ALIGN_CENTER, "Health:%-2d", health);
                msg[0]= 0;
            }
            if (strncmp(msg, "<pc", 3) == 0) // <pcxx> show player and color text (centered)
            {
                buff2[0] = msg[3];
                buff2[1] = msg[4];
                buff2[2] = 0;
                int pco = atoi(buff2);
                int ans = mBitmap.zz[1][9];
                al_draw_bitmap(mBitmap.player_tile[pco][ans], dx+sxc-40, sy, 0 );
                al_draw_text(mFont.pr8, mColor.pc[pco], dx+sxc+24-40, sy+7, 0, mColor.color_name[pco]);
                msg[0]= 0;
            }
            if (strncmp(msg, "<p", 2) == 0) // <pxx> show player (left just)
            {
                processed_tag_this_time_through = 1;
                buff2[0] = msg[2];
                buff2[1] = msg[3];
                buff2[2] = 0;
                int pco = atoi(buff2);
                int ans = mBitmap.zz[1][9];
                al_draw_bitmap(mBitmap.player_tile[pco][ans], dx+sx, sy, 0 );
                mMiscFnx.chop_first_x_char(msg, 5);
                xindent +=24;
            }
            if (strncmp(msg, "<sb", 3) == 0) // <sxxx> show shape left just) // for block tiles instead of tiles
            {
               processed_tag_this_time_through = 1;
               buff2[0] = msg[3];
               buff2[1] = msg[4];
               buff2[2] = msg[5];
               buff2[3] = 0;
               int ans = atoi(buff2);
               al_draw_bitmap(mBitmap.tile[ans], dx+sx, sy, 0 );
               mMiscFnx.chop_first_x_char(msg, 7);
               xindent +=24;
            }

            else if (strncmp(msg, "<sc", 3) == 0)   // <scxxx> show shape centered)
            {
               processed_tag_this_time_through = 1;
               buff2[0] = msg[3];
               buff2[1] = msg[4];
               buff2[2] = msg[5];
               buff2[3] = 0;

               int s = atoi(buff2);
               al_draw_bitmap(mBitmap.sprite[s], dx+sxc, sy, 0 );
               msg[0]= 0;
            }



            else if (strncmp(msg, "<s", 2) == 0)   // <sxxx> show shape left just)
            {
               processed_tag_this_time_through = 1;
               buff2[0] = msg[2];
               buff2[1] = msg[3];
               buff2[2] = msg[4];
               buff2[3] = 0;
               int ans = atoi(buff2);
               al_draw_bitmap(mBitmap.sprite[ans], dx+sx, sy, 0 );
               mMiscFnx.chop_first_x_char(msg, 6);
               xindent +=24;
            }









            if (strncmp(msg, "<ms", 2) == 0) // <msxxxxxxx....> show 20 shapes (left just)
            {
               int z;
               for(z=0; z < 20; z++)
               {
                  buff2[0] = msg[3+z*3];
                  buff2[1] = msg[4+z*3];
                  buff2[2] = msg[5+z*3];
                  buff2[3] = 0;
                  int ans = atoi(buff2);
                  al_draw_bitmap(mBitmap.tile[ans], dx+sx+(z*20), sy, 0 );
               }
               msg[0]= 0;
            }
            if (strncmp(msg, "<l", 2) == 0) // <lxx> line color xx (left just)
            {
               processed_tag_this_time_through = 1;
               buff2[0] = msg[2];
               buff2[1] = msg[3];
               buff2[2] = 0;
               color = atoi(buff2);
               mMiscFnx.chop_first_x_char(msg, 5);
            }
            if (strncmp(msg, "<h", 2) == 0) // <lxx> line color xx (left just) plus 4 for y align
            {
               processed_tag_this_time_through = 1;
               buff2[0] = msg[2];
               buff2[1] = msg[3];
               buff2[2] = 0;
               color = atoi(buff2);
               mMiscFnx.chop_first_x_char(msg, 5);
               tay=3;
            }
            if (strncmp(msg, "<c", 2) == 0) // <cxx> line color xx (centered)
            {
               processed_tag_this_time_through = 1;
               buff2[0] = msg[2];
               buff2[1] = msg[3];
               buff2[2] = 0;
               color = atoi(buff2);
               mMiscFnx.chop_first_x_char(msg, 5);
               just = 1;
            }
            if (strncmp(msg, "<b", 2) == 0) // <bxx> draw a line in color xx
            {
               buff2[0] = msg[2];
               buff2[1] = msg[3];
               buff2[2] = 0;
               color = atoi(buff2);
               mMiscFnx.chop_first_x_char(msg, 5);
               al_draw_line(dx+20, sy+16, dx+620, sy+16, mColor.pc[color], 1);
               msg[0]= 0;
            }

            // by this point we should have processed and stripped any tag from the beginning of the line
            // if there was a tag we didn't process it will be printed as text
            // now we search for the beginning of another tag "<"
            // if we find one, we chop out the text up to point and print it
            // then we will run this loop again to process the next tag
            // if we don't find another, we will print the whole line

            char txt[200];                        // line to print
            strcpy(txt, msg);                     // by default txt will have all of msg
            nexttag = -1;                         // default if no next tag found

            if ((!processed_tag_this_time_through) && (msg[0] == '<')) // bad tag
               msg[0] = '*';

            int len = strlen(msg);
            if (len>1)
               for (int x=0; x<len; x++)
                  if (msg[x] == '<')
                  {
                     nexttag = x;
                     break;
                  }
            if (nexttag != -1)                    // another '<' was found
            {
               txt[nexttag] = 0;                  // terminate 'txt' with NULL to shorten string
               mMiscFnx.chop_first_x_char(msg, nexttag);   // remove this from the beginning of 'msg'
            }
            if (just) al_draw_text(mFont.pr8, mColor.pc[color], dx+320,          12+sy,     ALLEGRO_ALIGN_CENTER, txt );
            else      al_draw_text(mFont.pr8, mColor.pc[color], dx+20 + xindent, 12+sy+tay,                    0, txt );

            xindent += strlen(txt) * 8;
         } // end of while nexttag != -1
      } // end of cycle lines


      mEventQueue.proc(1);

      line -= mInput.mouse_dz * 4;
      mInput.mouse_dz = 0;

      if (mInput.key[ALLEGRO_KEY_ESCAPE][0])  quit = 1;
      if (mInput.key[ALLEGRO_KEY_UP][0])   line --;
      if (mInput.key[ALLEGRO_KEY_DOWN][0]) line ++;
      if (mInput.key[ALLEGRO_KEY_HOME][0]) line = 0;
      if (mInput.key[ALLEGRO_KEY_END][0])  line = last_pos;

      if (mInput.key[ALLEGRO_KEY_S][0]) load_help();


      if (mInput.key[ALLEGRO_KEY_PGUP][3])
      {
         while ((strncmp(help_string[--line], "<section>", 9) != 0) && (line > 0));
      }
      if (mInput.key[ALLEGRO_KEY_PGDN][3])
      {
         while ((strncmp(help_string[++line], "<section>", 9) != 0) && (line < line_count - lpp));
      }

      // limits
      if (line < 0)  line = 0;
      if (line > last_pos)  line = last_pos;
      if (got_num) al_draw_textf(mFont.pr8, mColor.pc[ftc], dx+320, mDisplay.SCREEN_H-9, ALLEGRO_ALIGN_CENTER, "jump to section %1d_", got_num-48);
      if (mInput.key_pressed_ASCII)
      {
          int k = mInput.key_pressed_ASCII;
          if ((k>47) && (k<58))   // if 0-9
          {
             if (got_num) // last keypress was num
             {
                int sn = (got_num-48)*10 + (k-48);
                if (sn < num_sections) line = section_first_lines[sn];
                got_num = 0;
             }
             else got_num = k;
          }
          else got_num = 0; // keypressed but not num
      }


      if (mLoop.frame_num % 40 == 0)  load_help();


      al_flip_display();
      mLoop.frame_num++;
      mBitmap.update_animation();

      if (mLoop.frame_num % 4 == 0)
      {
         if (++warp_anim > 9) warp_anim = 0;
         if (++portal_anim > 3) portal_anim = 0;
      }


      al_rest(0.02);
      while ((mInput.key[ALLEGRO_KEY_ESCAPE][0]) || (mInput.mouse_b[2][0]))
      {
         quit = 1;
         mEventQueue.proc(1);
      }
   }  // end of while not quit
   al_destroy_bitmap(sta1);
   al_destroy_bitmap(sta2);
   al_destroy_bitmap(sta3);
   al_destroy_bitmap(sta4);
   al_destroy_bitmap(sta5);
   al_destroy_bitmap(sel1);
   al_destroy_bitmap(sel2);
   al_destroy_bitmap(sel3);
   al_destroy_bitmap(sel4);
   al_destroy_bitmap(eds1);
   al_destroy_bitmap(flt1);
   al_destroy_bitmap(ged1);
   al_destroy_bitmap(tih1);
   al_destroy_bitmap(tih2);
   al_destroy_bitmap(tih3);
   al_destroy_bitmap(tih4);
   al_destroy_bitmap(tih5);
   al_destroy_bitmap(tih6);
   al_destroy_bitmap(tih7);
   al_destroy_bitmap(tih8);
   al_destroy_bitmap(tih9);
   al_destroy_bitmap(tiha);
   al_destroy_bitmap(tihb);
   al_destroy_bitmap(tihc);
   al_destroy_bitmap(tihd);
   al_destroy_bitmap(tihe);
   al_destroy_bitmap(tihf);
   al_destroy_bitmap(tihg);
   al_destroy_bitmap(tihh);

   al_destroy_bitmap(hlift);
   mLoop.help_screens_running = 0;
}
