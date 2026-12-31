// mwLogo.cpp

#include "pm.h"
#include "mwLogo.h"
#include "mwDisplay.h"
#include "mwFont.h"
#include "mwColor.h"
#include "mwInput.h"
#include "mwEventQueue.h"
#include "mwScreen.h"


mwLogo mLogo;

mwLogo::mwLogo()
{
   logo_text_bitmaps_create = 1;
   initialize();
}

void mwLogo::initialize()
{
   seed_logo();
   fill_logo();
}

void mwLogo::seed_logo()
{
   // outer arms start and end pos are fixed
   points[0][0] = -200;
   points[0][1] = 0;
   points[0][6] = -200;
   points[0][7] = -200;

   points[1][0] = 0;
   points[1][1] = 0;
   points[1][6] = 0;
   points[1][7] = -200;

   points[4][0] = 0;
   points[4][1] = 0;
   points[4][6] = 0;
   points[4][7] = 200;

   points[5][0] = 200;
   points[5][1] = 0;
   points[5][6] = 200;
   points[5][7] = 200;


   // outer arm (spline 0) control points
   points[0][2] = -115;
   points[0][3] = -93;
   points[0][4] = -105;
   points[0][5] = -169;



   // inner arm (spline 2) control points
   points[2][0] = -170;
   points[2][1] = -170;
   points[2][2] = -123;
   points[2][3] = -168;
   points[2][4] = -107;
   points[2][5] = -147;
   points[2][6] = -91;
   points[2][7] = -131;


   // 'D' has only 1 spline, start point and first control point are mirrored in the y axis
   points[8][0] = -70;
   points[8][1] = -40;
   points[8][2] = 132;
   points[8][3] = -88;
}

// 0 1 'M' outer arms
// 2 3 'M' inner arms
// 4 5 'W' outer arms
// 6 7 'W' inner arms
// 8   'D'

// 0 is copied to 1 4 5
// 2 is copied to 3 6 7

// the height and width of M and W are 200

// they meet at the lower right corner of M and the upper left corner of W
// that spot is the origin (0, 0) and also the center of the entire grid
// this makes scaling easy as I can multiply all the values by a scaler
// or just all the x or y values



void mwLogo::fill_logo()
{
   // --- outer arms ---
   // mirror spline 0 to 1, 4, 5

   // get control point offsets from spline 0 (relative to point 0)
   float cp1x = points[0][0] - points[0][2];
   float cp1y = points[0][1] - points[0][3];
   float cp2x = points[0][0] - points[0][4];
   float cp2y = points[0][1] - points[0][5];

   // apply offsets other splines
   points[1][2] = points[1][0] + cp1x;
   points[1][3] = points[1][1] - cp1y;
   points[1][4] = points[1][0] + cp2x;
   points[1][5] = points[1][1] - cp2y;

   points[4][2] = points[4][0] - cp1x;
   points[4][3] = points[4][1] + cp1y;
   points[4][4] = points[4][0] - cp2x;
   points[4][5] = points[4][1] + cp2y;

   points[5][2] = points[5][0] + cp1x;
   points[5][3] = points[5][1] + cp1y;
   points[5][4] = points[5][0] + cp2x;
   points[5][5] = points[5][1] + cp2y;

   // --- inner arms ---
   // mirror spline 2 to 3, 6, 7

   // get spline 2 (inner arm seed) offsets relative to spline 0 (outer arm seed) p0
   float ia1x = points[0][0] - points[2][0]; // inner arm p01
   float ia1y = points[0][1] - points[2][1]; // inner arm p0y
   float ia2x = points[0][0] - points[2][6]; // inner arm p3x
   float ia2y = points[0][1] - points[2][7]; // inner arm p3x

   // get inner arm control point offsets relative to spline 2 p0
   cp1x = points[2][0] - points[2][2]; // inner arm x1
   cp1y = points[2][1] - points[2][3]; // inner arm y1
   cp2x = points[2][0] - points[2][4]; // inner arm x2
   cp2y = points[2][1] - points[2][5]; // inner arm y2

   // apply to other inner arms
   points[3][0] = points[1][0] + ia1x;
   points[3][1] = points[1][1] - ia1y;
   points[3][6] = points[1][0] + ia2x;
   points[3][7] = points[1][1] - ia2y;

   points[3][2] = points[3][0] + cp1x;
   points[3][3] = points[3][1] - cp1y;
   points[3][4] = points[3][0] + cp2x;
   points[3][5] = points[3][1] - cp2y;

   points[6][0] = points[4][0] - ia1x;
   points[6][1] = points[4][1] + ia1y;
   points[6][6] = points[4][0] - ia2x;
   points[6][7] = points[4][1] + ia2y;

   points[6][2] = points[6][0] - cp1x;
   points[6][3] = points[6][1] + cp1y;
   points[6][4] = points[6][0] - cp2x;
   points[6][5] = points[6][1] + cp2y;

   points[7][0] = points[5][0] + ia1x;
   points[7][1] = points[5][1] + ia1y;
   points[7][6] = points[5][0] + ia2x;
   points[7][7] = points[5][1] + ia2y;

   points[7][2] = points[7][0] + cp1x;
   points[7][3] = points[7][1] + cp1y;
   points[7][4] = points[7][0] + cp2x;
   points[7][5] = points[7][1] + cp2y;

   // --- spline 8 - used for 'd'
   // mirror upper points to lower with same x
   points[8][6] =  points[8][0]; // same x
   points[8][7] = -points[8][1]; // mirror y
   points[8][4] =  points[8][2]; // same x
   points[8][5] = -points[8][3]; // mirror y
}





// my version of spline with circle endpoints
void mwLogo::mspline(float *par, ALLEGRO_COLOR col, int thickness)
{
   al_draw_spline(par, col, thickness);
   float r = (float)thickness * .8;
   al_draw_filled_circle(par[0], par[1], r, col);
   al_draw_filled_circle(par[6], par[7], r, col);
}

// my version of spline with thickness and fading
void mwLogo::mfspline(float *par, int col, int thickness)
{
   ALLEGRO_COLOR c = mColor.pc[col];
   float r, g, b;
   al_unmap_rgb_f(c, &r, &g, &b);

   for (int a = thickness; a>0; a--)
   {
      float f = (float)(a) / (float)(thickness); // fade in
      mspline(par, al_map_rgb_f(r*f, g*f, b*f), a);
   }
}




void mwLogo::draw_logo(float x, float y, float x_scale, float y_scale)
{
   int c1 = 10; //color 1 (red)
   int c2 = 8;  //color 2 (purple)

   // get thickness from max scale, x or y
   float max_scale = fabs(x_scale);
   if (fabs(y_scale) > fabs(x_scale)) max_scale = fabs(y_scale);
   float t = 1 + max_scale * 9;

   float draw_points[9][8];

   // apply scale
   for (int j=0; j<9; j++)
      for (int i=0; i<8; i+=2)
      {
         draw_points[j][i]   = points[j][i]   * x_scale;
         draw_points[j][i+1] = points[j][i+1] * y_scale;
      }

   // apply offset
   for (int j=0; j<9; j++)
      for (int i=0; i<8; i+=2)
      {
         draw_points[j][i]   += x;
         draw_points[j][i+1] += y;
      }

   // drawing order
   int order = 0; // normal with inner arms in front
   if (x_scale < 0) order = !order;
   if (y_scale < 0) order = !order;

   if (order)
   {
      mfspline(draw_points[8], c1, t);
      mfspline(draw_points[2], c1, t);
      mfspline(draw_points[3], c1, t);
      mfspline(draw_points[6], c1, t);
      mfspline(draw_points[7], c1, t);
      mfspline(draw_points[0], c2, t);
      mfspline(draw_points[1], c2, t);
      mfspline(draw_points[4], c2, t);
      mfspline(draw_points[5], c2, t);
   }
   else
   {
      mfspline(draw_points[0], c2, t);
      mfspline(draw_points[1], c2, t);
      mfspline(draw_points[4], c2, t);
      mfspline(draw_points[5], c2, t);
      mfspline(draw_points[8], c1, t);
      mfspline(draw_points[2], c1, t);
      mfspline(draw_points[3], c1, t);
      mfspline(draw_points[6], c1, t);
      mfspline(draw_points[7], c1, t);
   }

   // show the rest of the name
   float xs = x_scale * 2;
   float ys = y_scale * 3;
   idw(1, (int)(x - 54  * x_scale), (int)(y - 130 * y_scale), xs, ys); // ichael
   idw(2, (int)(x + 90  * x_scale), (int)(y -  15 * y_scale), xs, ys); // avid
   idw(3, (int)(x + 146 * x_scale), (int)(y + 120 * y_scale), xs, ys); // eiss
}













void mwLogo::idw(int txt, float x, float y, float x_scale, float y_scale)
{
   //just like mtext only with predrawn text bitmaps
   // used only by mdw logo animation

   int bbx1, bby1, bbw1, bbh1;
   al_get_text_dimensions(mFont.acha, "ichael", &bbx1, &bby1, &bbw1, &bbh1);

   if (logo_text_bitmaps_create)
   {
      logo_text_bitmaps_create = 0;

      al_destroy_bitmap(logo_ichael);
      logo_ichael = al_create_bitmap(bbw1,bbh1);
      al_set_target_bitmap(logo_ichael);
      al_clear_to_color(al_map_rgba(0,0,0,0));
      al_draw_text(mFont.acha, mColor.pc[8], 0-bbx1, 0-bby1, 0, "ichael");

      al_destroy_bitmap(logo_avid);
      logo_avid = al_create_bitmap(bbw1,bbh1);
      al_set_target_bitmap(logo_avid);
      al_clear_to_color(al_map_rgba(0,0,0,0));
      al_draw_text(mFont.acha, mColor.pc[90], 0-bbx1, 0-bby1, 0, "avid");

      al_destroy_bitmap(logo_eiss);
      logo_eiss = al_create_bitmap(bbw1,bbh1);
      al_set_target_bitmap(logo_eiss);
      al_clear_to_color(al_map_rgba(0,0,0,0));
      al_draw_text(mFont.acha, mColor.pc[8], 0-bbx1, 0-bby1, 0, "eiss");
   }

   // scale the scale...
   x_scale *=  72 / (float) al_get_font_line_height(mFont.acha);
   y_scale *=  24 / (float) al_get_font_line_height(mFont.acha);

   int flags = 0;
   if (x_scale < 0) flags |= ALLEGRO_FLIP_HORIZONTAL;
   if (y_scale < 0) flags |= ALLEGRO_FLIP_VERTICAL;

   // offset x pos if scale is negative
   if (x_scale < 0) x -= abs( (int) ((float)bbw1 * x_scale) );

   // offset y pos if scale is negative
   if (y_scale < 0) y -= abs( (int) ((float)bbh1 * y_scale) );

   al_set_target_backbuffer(mDisplay.display);

   if (txt == 1) al_draw_scaled_rotated_bitmap(logo_ichael, 0, 0, x, y, fabs(x_scale), fabs(y_scale), 0, flags);
   if (txt == 2) al_draw_scaled_rotated_bitmap(logo_avid,   0, 0, x, y, fabs(x_scale), fabs(y_scale), 0, flags);
   if (txt == 3) al_draw_scaled_rotated_bitmap(logo_eiss,   0, 0, x, y, fabs(x_scale), fabs(y_scale), 0, flags);
}

// main menu and help screens use this
void mwLogo::mdw_an(float x, float y, float sc)
{
   float base_scale = sc;
   float x_scale = base_scale;
   float y_scale = base_scale;

   // how many seq?
   // 1st static 128  0    - 127
   // y rot 256       128  - 383
   // 2nd static 128  384  - 511
   // x rot 192       512  - 703
   // xy rot 256      704  - 959
   // xlink 64        960  - 1023
   // total 1024

   if (++mdw_an_seq > 1023) mdw_an_seq = 0;

   // 1st static
   if (mdw_an_seq < 128)
   {
      x_scale = base_scale;
      y_scale = base_scale;
   }
   // y rot
   if ((mdw_an_seq > 127) && (mdw_an_seq < 384))
   {
      float nt = ((float)(mdw_an_seq - 128) / 256) * ALLEGRO_PI*2;
      y_scale = base_scale * cos(nt);
   }
   // 2nd static
   if ((mdw_an_seq > 383) && (mdw_an_seq < 512))
   {
      x_scale = base_scale;
      y_scale = base_scale;
   }
   // x rot
   if ((mdw_an_seq > 511) && (mdw_an_seq < 704))
   {
      float nt = ((float)(mdw_an_seq - 512) / 256) * ALLEGRO_PI*2;
      x_scale = base_scale * cos(nt);
   }
   // xy rot
   if ((mdw_an_seq > 703) && (mdw_an_seq < 960))
   {
      float nt = ((float)(mdw_an_seq - 705) / 256) * ALLEGRO_PI*2;
      x_scale = base_scale * sin(nt);
      y_scale = base_scale * cos(nt);
   }
   // x link
   if ((mdw_an_seq > 959) && (mdw_an_seq < 1024))
   {
      float nt = ((float)(mdw_an_seq - 705) / 256) * ALLEGRO_PI*2;
      x_scale = base_scale * sin(nt);
   }
   draw_logo(x, y, x_scale, y_scale);
}





// splash screen uses an2
int mwLogo::mdw_an2()
{
   float x_scale = mScreen.splash_logo_scale;
   float y_scale = mScreen.splash_logo_scale;

   // 1st grow while rotating 256   0    - 255
   // 2nd xlink                64   256  - 319
   // 3nd static              128   320  - 447
   // 4th spin back for dual  192   448  - 639
   // 5th dual flip           256   640  - 895
   // 6th spin back to orig    64   896  - 959
   // total shrink frames 320 (mode 5 and 6)

   if (++mdw_an_seq > 959) return 1;

   // grow and spin in both axis
   if ((mdw_an_seq > -1) && (mdw_an_seq < 256))
   {
      float nt = ((float)(mdw_an_seq - 0) / 256) * ALLEGRO_PI*2;
      float s = (float)mdw_an_seq / 320;
      if (s > 1) s = 1;
      x_scale = s * mScreen.splash_logo_scale * sin(nt);
      y_scale = s * mScreen.splash_logo_scale * cos(nt);
   }
   // fix x scale
   if ((mdw_an_seq > 255) && (mdw_an_seq < 319))
   {
      float nt = ((float)(mdw_an_seq - 256) / 256) * ALLEGRO_PI*2;
      float s = (float)mdw_an_seq / 320;
      if (s > 1) s = 1;
      x_scale = s * mScreen.splash_logo_scale * sin(nt);
      y_scale = s * mScreen.splash_logo_scale;
   }
   // freeze
   if ((mdw_an_seq > 319) && (mdw_an_seq < 448))
   {
      x_scale = mScreen.splash_logo_scale;
      y_scale = mScreen.splash_logo_scale;
   }
   // spin back to prepare for dual flip...
   if ((mdw_an_seq > 447) && (mdw_an_seq < 640))
   {
      float nt = ((float)(mdw_an_seq - 448) / 256) * ALLEGRO_PI*2;
      x_scale = mScreen.splash_logo_scale * cos(nt);
   }
   // shrink and move
   if ((mdw_an_seq > 639) && (mdw_an_seq < 960))
   {
      mScreen.splash_logo_x     -= mScreen.splash_logo_x_dec;
      mScreen.splash_logo_y     -= mScreen.splash_logo_y_dec;
      mScreen.splash_logo_scale -= mScreen.splash_logo_scale_dec;
   }
   // dual flip
   if ((mdw_an_seq > 639) && (mdw_an_seq < 896))
   {
      float nt = ((float)(mdw_an_seq - 640) / 256) * ALLEGRO_PI*2;
      x_scale = mScreen.splash_logo_scale * sin(nt);
      y_scale = mScreen.splash_logo_scale * cos(nt);
   }
   // back to original
   if ((mdw_an_seq > 895) && (mdw_an_seq < 960))
   {
      float nt = ((float)(mdw_an_seq - 896) / 256) * ALLEGRO_PI*2;
      x_scale = mScreen.splash_logo_scale * sin(nt);
      y_scale = mScreen.splash_logo_scale;
   }
   draw_logo(mScreen.splash_logo_x, mScreen.splash_logo_y, x_scale, y_scale);
   return 0;
}



void mwLogo::splash_screen()
{
   mdw_an_seq = 0;
   mScreen.set_menu_logo_level_positions_and_sizes();
   int quit = 0;

   mInput.key_or_mouse_pressed = 0;



   mEventQueue.proc(1);

   mScreen.draw_large_text_overlay(1, 8);

   al_flip_display();
   al_clear_to_color(al_map_rgb(0, 0, 0));

   if (!quit)
      for (int i=0; i<220; i++)
      {
         while (!mEventQueue.menu_update) mEventQueue.proc(1);
         mEventQueue.menu_update = 0;

         if (mInput.key_or_mouse_pressed)
         {
            quit = 1;
            i = 1000;
         }
      }
   if (quit)
   {
      al_clear_to_color(al_map_rgb(0,0,0));
      al_flip_display();
   }

   if (!quit)
   {
      mw_text(mFont.sauc, 12, .80, "created by:");
      al_flip_display();
   }

   if (!quit)
      for (int i=0; i<120; i++)
      {
         while (!mEventQueue.menu_update) mEventQueue.proc(1);
         mEventQueue.menu_update = 0;
         if (mInput.key_or_mouse_pressed)
         {
            quit = 1;
            i = 1000;
         }
      }
   if (quit)
   {
      al_clear_to_color(al_map_rgb(0,0,0));
      al_flip_display();
   }

   while (!quit)
   {
      al_clear_to_color(al_map_rgb(0,0,0));
      quit = mdw_an2();
      al_flip_display();
      while (!mEventQueue.menu_update) mEventQueue.proc(1);
      mEventQueue.menu_update = 0;
      if (mInput.key_or_mouse_pressed) quit = 1;
   }

   al_clear_to_color(al_map_rgb(0,0,0));
   al_flip_display();

   mdw_an_seq = 0;
}


// used by "created by:"
void mwLogo::mw_text(ALLEGRO_FONT *tf, int col, float x_pc, const char * txt)
{
   int bbx1, bby1, bbw1, bbh1;
   al_get_text_dimensions(tf, txt, &bbx1, &bby1, &bbw1, &bbh1);
   ALLEGRO_BITMAP *t1 = al_create_bitmap(bbw1, bbh1);
   al_set_target_bitmap(t1);
   al_clear_to_color(al_map_rgba(0,0,0,0));
   al_draw_text(tf, mColor.pc[col], 0-bbx1, 0-bby1, 0, txt);
   float xs = ( (float)mDisplay.SCREEN_W * x_pc) / (float) bbw1 ; // x scale
   al_set_target_backbuffer(mDisplay.display);
   al_draw_scaled_rotated_bitmap(t1, bbw1/2, bbh1/2, mDisplay.SCREEN_W/2, mDisplay.SCREEN_H/2, xs, xs, 0, 0);
   al_destroy_bitmap(t1);
}

void mwLogo::spline_test()
{
   float x_scale = 1.0;
   float y_scale = 1.0;

   float x_scale_inc = 0.01;
   float y_scale_inc = 0.01;


   int quit = 0;
   while (!quit)
   {

      if (mInput.key[ALLEGRO_KEY_RIGHT][0])
      {
         x_scale += x_scale_inc;
      }
      if (mInput.key[ALLEGRO_KEY_LEFT][0])
      {
         x_scale -= x_scale_inc;

      }
      if (mInput.key[ALLEGRO_KEY_UP][0])
      {
         y_scale += y_scale_inc;
      }
      if (mInput.key[ALLEGRO_KEY_DOWN][0])
      {
         y_scale -= y_scale_inc;
      }

      draw_logo(mDisplay.SCREEN_W/2, mDisplay.SCREEN_H/2, x_scale, y_scale);
      al_flip_display();
      al_clear_to_color(al_map_rgb(0,0,0));

      while (!mEventQueue.menu_update) mEventQueue.proc(1);
      mEventQueue.menu_update = 0;

      if (mInput.key[ALLEGRO_KEY_ESCAPE][0])
      {
         while (mInput.key[ALLEGRO_KEY_ESCAPE][0]) mEventQueue.proc(1);
         quit = 1;
      }


   }
}


void mwLogo::redraw_spline(int s, int sxc, int syc)
{
   // gridlines every 20
   for (int i=-200; i<=200; i+=20)
   {
      al_draw_line(sxc+i, syc-200, sxc+i, syc+200, mColor.pc[15+160], 0);
      al_draw_line(sxc-200, syc+i, sxc+200, syc+i, mColor.pc[15+160], 0);
   }

   // gridlines every 100
   for (int i=-200; i<=200; i+=100)
   {
      al_draw_line(sxc+i, syc-220, sxc+i, syc+200, mColor.White, 0);
      al_draw_textf(mFont.pixl, mColor.pc[15], sxc+i, syc-232, ALLEGRO_ALIGN_CENTRE, "%+d", i);
      al_draw_line(sxc-220, syc+i, sxc+200, syc+i, mColor.White, 0);
      al_draw_textf(mFont.pixl, mColor.pc[15], sxc-234, syc+i-6, ALLEGRO_ALIGN_CENTRE, "%+4d", i);
   }

   draw_logo(sxc, syc, 1.0, 1.0);


   // current spline
   al_draw_textf(mFont.pr8, mColor.pc[15], sxc-200, syc+212, 0, "current spline:%d -- Change with [UP] and [DOWN]", s);
   for (int i=0; i<8; i+=2)
   {
      // draw green circles on control points
      al_draw_circle(points[s][i]+sxc, points[s][i+1]+syc, 4, mColor.pc[11], 1);

      // draw info for current spline
      al_draw_textf(mFont.pr8, mColor.pc[15], sxc-200, syc+220+i*4, 0, "x:%-4.0f y:%-4.0f", points[s][i], points[s][i+1] );
   }
}

void mwLogo::spline_adjust()
{
   // spline center
   int sxc = 400;
   int syc = 400;

   al_show_mouse_cursor(mDisplay.display);
   int current_spline = 0;
   int quit = 0;
   while (!quit)
   {
      al_clear_to_color(al_map_rgb(0,0,0));
      redraw_spline(current_spline, sxc, syc);
      int mx = mInput.mouse_x-sxc;
      int my = mInput.mouse_y-syc;
      for (int i=0; i<8; i+=2)
      {
         int px = points[current_spline][i+0];
         int py = points[current_spline][i+1];
         if ((mx > px-4) && (mx < px+4) && (my > py-4) && (my < py+4))
         {
            // red circle to show hovered point
            al_draw_circle(points[current_spline][i]+sxc, points[current_spline][i+1]+syc, 6, mColor.pc[10], 2);
            while (mInput.mouse_b[1][0])
            {
               // adjust points with mouse position
               points[current_spline][i+0] = mInput.mouse_x-sxc;
               points[current_spline][i+1] = mInput.mouse_y-syc;

               // copy to other splines
               fill_logo();

               al_clear_to_color(al_map_rgb(0,0,0));
               redraw_spline(current_spline, sxc, syc);

               // red circle to show point being adjusted
               al_draw_circle(points[current_spline][i]+sxc, points[current_spline][i+1]+syc, 6, mColor.pc[10], 3);

               al_flip_display();
               mEventQueue.proc(1);
            }
         }
      }

      al_flip_display();
      mEventQueue.proc(1);

      if (mInput.key[ALLEGRO_KEY_UP][3])
      {
         if (current_spline == 0) current_spline = 2;
         else if (current_spline == 2) current_spline = 8;
      }
      if (mInput.key[ALLEGRO_KEY_DOWN][3])
      {
         if (current_spline == 2) current_spline = 0;
         else if (current_spline == 8) current_spline = 2;
      }
      if ((mInput.key[ALLEGRO_KEY_ESCAPE][3]) || (mInput.mouse_b[2][3])) quit = 1;
   }
}


