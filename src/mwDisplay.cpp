// mwDisplay.cpp

#include "pm.h"
#include "mwDisplay.h"
#include "mwWindowManager.h"
#include "mwBitmap.h"
#include "mwLoop.h"
#include "mwConfig.h"
#include "mwScreen.h"
#include "mwInput.h"
#include "mwGameMoves.h"
#include "mwTriggerEvent.h"
#include "mwLevel.h"
#include "mwLog.h"
#include "mwVisualLevel.h"
#include "mwMain.h"
#include "mwEventQueue.h"

#include "mwSettings.h"
#include "mwBottomMessage.h"
#include "mwDemoRecord.h"
#include "mwGameEvent.h"
#include "mwGameState.h"
#include "mwLevelEditor.h"


mwDisplay mDisplay;

void mwDisplay::mw_set_clipping_rect(float x, float y, float w, float h)
{
   al_set_clipping_rectangle(x * display_transform_double, y * display_transform_double, w * display_transform_double, h * display_transform_double);
}

void mwDisplay::set_scale_factor(float new_scale_factor, int instant)
{
   if ((scale_factor_holdoff <= 0) || (instant))
   {
      scale_factor = new_scale_factor;
      scale_factor_holdoff = 10;
      // enforce max and min
      if (scale_factor < .2) scale_factor = .2;
      if (scale_factor > 40) scale_factor = 40;
      show_scale_factor = 80;
      mConfig.save_config(PM_CFG_SAVE_DISPLAY);
      if (instant) scale_factor_current = scale_factor;
   }
}

void mwDisplay::proc_scale_factor_change()
{
   float scale_factor_mlt = 0.01;

   if (show_scale_factor    > 0) show_scale_factor--;
   if (scale_factor_holdoff > 0) scale_factor_holdoff--;

   if (scale_factor_current < scale_factor)
   {
       scale_factor_current *= (1.0 + scale_factor_mlt);
       if (scale_factor_current > scale_factor) scale_factor_current = scale_factor; // if we overshoot set to exact to prevent oscillation

   }
   if (scale_factor_current > scale_factor)
   {
       scale_factor_current *= (1.0 - scale_factor_mlt);
       if (scale_factor_current < scale_factor) scale_factor_current = scale_factor; // if we overshoot set to exact to prevent oscillation
   }
}

/*
these custom change scale functions have one purpose
in the rocket cutscene at the end I need to do a scale change
that takes an exact number of frames to get from start to finish
and I don't want to do the linear adding to scale

A = P(1+r)^t
A = P(1+r/n)^nt
solve for mlt
r = n( \nt/ A/P -1)

in my case n = 1;
A = P(1+r)^t
r = (A/P)^(1/t)-1
*/


void mwDisplay::set_custom_scale_factor(float new_scale_factor, int time)
{
   // set custom_scale_factor_inc so that it will get to the target in time frames
   scale_factor = new_scale_factor;
   if (scale_factor < .2) scale_factor = .2;
   if (scale_factor > 40) scale_factor = 40;
   custom_scale_factor_mlt = pow((scale_factor/scale_factor_current), (1.0/(float)time) ) - 1;
}

void mwDisplay::proc_custom_scale_factor_change()
{
   if (scale_factor_current < scale_factor)
   {
       scale_factor_current *= (1.0 + custom_scale_factor_mlt);
       if (scale_factor_current > scale_factor) scale_factor_current = scale_factor; // if we overshoot set to exact to prevent oscillation
   }
   if (scale_factor_current > scale_factor)
   {
       scale_factor_current *= (1.0 - custom_scale_factor_mlt);
       if (scale_factor_current < scale_factor) scale_factor_current = scale_factor; // if we overshoot set to exact to prevent oscillation
   }
}


void mwDisplay::auto_set_display_transform_double()
{
   display_transform_double = 1;

   if (disp_w_curr > 1023) display_transform_double = 2;
   if (disp_h_curr > 1023) display_transform_double = 2;

   if (disp_w_curr < 1024) display_transform_double = 1;
   if (disp_h_curr < 700)  display_transform_double = 1;

   if (mLoop.help_screens_running)
   {
      if (disp_w_curr > 1279) display_transform_double = 2;
      if (disp_w_curr < 1280) display_transform_double = 1;
   }
}

void mwDisplay::set_display_transform(int sdt)
{
   // set and save 'saved_display_transform_double'
   saved_display_transform_double = sdt;
   mConfig.save_config(PM_CFG_SAVE_DISPLAY);

   // get original 'display_transform_double'
   int old_display_transform_double = display_transform_double;

   // set current 'display_transform_double'
   if (saved_display_transform_double == 0) auto_set_display_transform_double();
   else display_transform_double = saved_display_transform_double;

   // change the transform
   al_set_target_backbuffer(display);
   SCREEN_W = (float)disp_w_curr / (float)display_transform_double;
   SCREEN_H = (float)disp_h_curr / (float)display_transform_double;
   ALLEGRO_TRANSFORM trans;
   al_identity_transform(&trans);
   al_orthographic_transform(&trans, 0, 0, -1.0, SCREEN_W, SCREEN_H, 1.0);
   al_use_projection_transform(&trans);

   mScreen.set_menu_logo_level_positions_and_sizes();


   // when called from init_display, this is zero and should be ignored
   if (old_display_transform_double)
   {
      // get ratio of new / old
      float sfa = (float) display_transform_double / (float) old_display_transform_double;
      //printf("dtd:%d odtd:%d sfa:%f sf:%f\n", display_transform_double, old_display_transform_double, sfa, scale_factor);

      // change scale factor with ratio
      scale_factor /= sfa;

      // make change immediate
      scale_factor_current = scale_factor;


      // adjust window positions in demo record
      for (int a=0; a<(int)mDemoRecord.mWM.mW.size(); a++) mDemoRecord.mWM.mW[a].set_pos(mDemoRecord.mWM.mW[a].rect.x1/sfa, mDemoRecord.mWM.mW[a].rect.y1/sfa);

      // adjust window positions in level editor
      for (int a=0; a<(int)mLevelEditor.mWM.mW.size(); a++) mLevelEditor.mWM.mW[a].set_pos(mLevelEditor.mWM.mW[a].rect.x1/sfa, mLevelEditor.mWM.mW[a].rect.y1/sfa);

      // adjust position of demo control overlay
      mScreen.demo_controls_overlay_x = mScreen.demo_controls_overlay_x/sfa;
      mScreen.demo_controls_overlay_y = mScreen.demo_controls_overlay_y/sfa;

      // invalidate this so it gets recreated
      mVisualLevel.load_visual_level_select_done = 0;


      // timer to show dtd in frame
      show_dtd = 80;
   }


}



void mwDisplay::enforce_valid_window_pos()
{
   int debug_print = 0;
   int valid = 0;

   int th = 100; // threshold for less than x2, y2
   if (debug_print) printf("Checking for valid window position - x:%d y:%d\n", disp_x_wind, disp_y_wind);
   int num_adapters = al_get_num_video_adapters();
   ALLEGRO_MONITOR_INFO info;
   for (int i=0; i<num_adapters; i++)
   {
      al_get_monitor_info(i, &info);
      if ((disp_x_wind >= info.x1) && (disp_x_wind < info.x2 - th) && (disp_y_wind >= info.y1) && (disp_y_wind < info.y2 - th))
      {
         valid = 1;
         if (debug_print) printf("monitor:%d x1:%4d x2:%4d y1:%4d y2:%4d - valid \n"    , i, info.x1, info.x2, info.y1, info.y2);
      }
      else
         if (debug_print) printf("monitor:%d x1:%4d x2:%4d y1:%4d y2:%4d - not valid \n", i, info.x1, info.x2, info.y1, info.y2);
   }
   if (!valid)
   {
      if (debug_print) printf("window position not valid on any attached monitor, resetting to 100, 100 on primary display\n");
      disp_x_wind = 100;
      disp_y_wind = 100;
   }
}


int mwDisplay::init_display()
{
   int num_adapters = al_get_num_video_adapters();
   if (num_adapters == 0)
   {
      printf("No Display Adapters Found!\n");
      return 0;
   }

   if (fullscreen_monitor_num > num_adapters) fullscreen_monitor_num = 0;
   //al_set_new_display_adapter(0);
   al_set_new_display_adapter(fullscreen_monitor_num);

   ALLEGRO_MONITOR_INFO info;
   al_get_monitor_info(0, &info);
   desktop_width  = info.x2 - info.x1;
   desktop_height = info.y2 - info.y1;
   printf("Desktop Resolution: %dx%d\n", desktop_width, desktop_height);

   //show_display_adapters();
   //show_fullscreen_modes();

   al_set_new_display_option(ALLEGRO_COLOR_SIZE, 32, ALLEGRO_REQUIRE);

   // this is needed to make windows and opengl 4.3 work the same
   // see visual level select, etc..
   al_set_new_display_option(ALLEGRO_SINGLE_BUFFER, 1, ALLEGRO_REQUIRE);

   /*

   al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_REQUIRE);
   al_set_new_display_option(ALLEGRO_SAMPLES, 2, ALLEGRO_REQUIRE);

*/
  // al_set_new_display_option(ALLEGRO_SWAP_METHOD, 1, ALLEGRO_REQUIRE);
  // al_set_new_display_option(ALLEGRO_COLOR_SIZE, 16, ALLEGRO_SUGGEST);
  // al_set_new_display_option(ALLEGRO_VSYNC, 2, ALLEGRO_SUGGEST);

   // show_disp_values(0, 0, 1, 1, 1, "init");

   enforce_valid_window_pos();

   //show_disp_values(0, 0, 1, 1, 1, "pc");

   al_set_new_display_flags(ALLEGRO_WINDOWED | ALLEGRO_RESIZABLE);
   display = al_create_display(disp_w_wind, disp_h_wind);
   if (!display)
   {
      printf("Error creating display!\n");
      return 0;
   }

   if (fullscreen) set_fullscreen();
   else set_windowed();

   al_set_window_constraints(display, 320, 240, 0, 0);
   al_apply_window_constraints(display, 1);

   refresh_window_position_and_size();
   mConfig.save_config(PM_CFG_SAVE_DISPLAY);


   //printf("x:%d y:%d w:%d h:%4d\n", disp_x_curr, disp_y_curr, disp_w_curr, disp_h_curr);

//   set_display_transform();

   set_display_transform(saved_display_transform_double);

   set_window_title();

//   show_display_flags(al_get_display_flags(display));
//   show_display_options();
//   show_pixel_format(al_get_display_format(display));
//   show_display_orienation();
//   printf("refresh rate:%d\n", al_get_display_refresh_rate(display));

   return 1;
}

void mwDisplay::proc_display_change()
{
   if ((last_display_change_frame != mLoop.frame_num - 1) || (mLoop.state[1] == PM_PROGRAM_STATE_DEMO_RECORD)) // skip if just changed last frame
   {
      last_display_change_frame = mLoop.frame_num;

      al_acknowledge_resize(display); // important that this is here, later and it does not work as intended

      refresh_window_position_and_size();

      set_display_transform(saved_display_transform_double);

      mBitmap.rebuild_bitmaps();
      mConfig.save_config(PM_CFG_SAVE_DISPLAY);
      //show_disp_values(0, 1, 1, 1, 0, "get var and process_screen_change end");
      set_window_title();
   }
}

// when the window is moved, no events are sent (in linux)
// this function will poll and update display variables
void mwDisplay::refresh_window_position_and_size()
{
   al_get_window_position(display, &disp_x_curr, &disp_y_curr);
   disp_w_curr = al_get_display_width(display);
   disp_h_curr = al_get_display_height(display);

   if (fullscreen)
   {
      disp_x_full = disp_x_curr;
      disp_y_full = disp_y_curr;
      disp_w_full = disp_w_curr;
      disp_h_full = disp_h_curr;
   }
   else
   {
      disp_x_wind = disp_x_curr;
      disp_y_wind = disp_y_curr;
      disp_w_wind = disp_w_curr;
      disp_h_wind = disp_h_curr;
   }
}

void mwDisplay::toggle_fullscreen()
{
   //printf("toggle fullscreen\n");
   if (fullscreen) // change from fullscreen to windowed
   {
      set_windowed();
      //printf("toggle fullscreen to window\n");
   }
   else // change from windowed to fullscreen
   {
      //printf("toggle window to fullscreen\n");
      // update current position of window (this line is needed for linux)
      al_get_window_position(display, &disp_x_wind, &disp_y_wind);
      if (al_get_system_id() != ALLEGRO_SYSTEM_ID_XGLX) set_fullscreen_monitor_num_to_monitor_current_window_is_on();
      set_fullscreen();
   }
   proc_display_change();

}

void mwDisplay::set_windowed()
{
   fullscreen = 0;
   if (al_get_system_id() == ALLEGRO_SYSTEM_ID_XGLX)
   {
      al_set_display_flag(display, ALLEGRO_FULLSCREEN_WINDOW, 0);
      al_set_window_position(display, disp_x_wind, disp_y_wind);
   }
   else
   {
      al_set_display_flag(display, ALLEGRO_FRAMELESS, 0);
      al_resize_display(display, disp_w_wind, disp_h_wind);
      al_set_window_position(display, disp_x_wind, disp_y_wind);
   }
}

void mwDisplay::set_fullscreen()
{
   fullscreen = 1;
   if (al_get_system_id() == ALLEGRO_SYSTEM_ID_XGLX)
   {
      al_set_display_flag(display, ALLEGRO_FULLSCREEN_WINDOW, 1);
   }
   else
   {
      ALLEGRO_MONITOR_INFO info;
      al_get_monitor_info(fullscreen_monitor_num, &info);

      disp_x_full = info.x1;
      disp_y_full = info.y1;
      disp_w_full = info.x2 - info.x1;
      disp_h_full = info.y2 - info.y1;

      al_set_display_flag(display, ALLEGRO_FRAMELESS, 1);
      al_resize_display(display, disp_w_full, disp_h_full);
      al_set_window_position(display, disp_x_full, disp_y_full);
   }
}

void mwDisplay::set_fullscreen_monitor_num_to_monitor_current_window_is_on()
{
   int debug_print = 0;
   if (debug_print) printf("Detecting which monitor the current window is on (window pos x:%d y:%d\n", disp_x_curr, disp_y_curr);
   int mon = -1;
   ALLEGRO_MONITOR_INFO info;
   for (int i=0; i<al_get_num_video_adapters(); i++)
   {
      al_get_monitor_info(i, &info);
      if ((disp_x_curr >= info.x1) && (disp_x_curr < info.x2) && (disp_y_curr >= info.y1) && (disp_y_curr < info.y2))
      {
         mon = i;
         if (debug_print) printf("monitor:%d x1:%4d x2:%4d y1:%4d y2:%4d - window is on this monitor\n", i, info.x1, info.x2, info.y1, info.y2);
      }
      else
         if (debug_print) printf("monitor:%d x1:%4d x2:%4d y1:%4d y2:%4d - window is not on this monitor\n", i, info.x1, info.x2, info.y1, info.y2);
   }
   if (mon == -1)
   {
      printf ("Error, cannot detect which monitor the current window is on! Using monitor 0.\n");
      mon = 0;
   }
   fullscreen_monitor_num = mon;
}

void mwDisplay::show_bitmap_flags(int flags)
{
   printf("bitmap flags:\n");
   if (flags & ALLEGRO_MEMORY_BITMAP)       printf("ALLEGRO_MEMORY_BITMAP\n");
   if (flags & ALLEGRO_VIDEO_BITMAP)        printf("ALLEGRO_VIDEO_BITMAP\n");
   if (flags & ALLEGRO_CONVERT_BITMAP)      printf("ALLEGRO_CONVERT_BITMAP\n");
   if (flags & ALLEGRO_FORCE_LOCKING)       printf("ALLEGRO_FORCE_LOCKING\n");
   if (flags & ALLEGRO_NO_PRESERVE_TEXTURE) printf("ALLEGRO_NO_PRESERVE_TEXTURE\n");
   if (flags & ALLEGRO_ALPHA_TEST)          printf("ALLEGRO_ALPHA_TEST\n");
   if (flags & ALLEGRO_MIN_LINEAR)          printf("ALLEGRO_MIN_LINEAR\n");
   if (flags & ALLEGRO_MAG_LINEAR)          printf("ALLEGRO_MAG_LINEAR\n");
   if (flags & ALLEGRO_MIPMAP)              printf("ALLEGRO_MIPMAP\n");
}

void mwDisplay::show_pixel_format(int df)
{
   printf("pixel format:");
   if (df ==  0) printf("ALLEGRO_PIXEL_FORMAT_ANY\n");
   if (df ==  1) printf("ALLEGRO_PIXEL_FORMAT_ANY_NO_ALPHA\n");
   if (df ==  2) printf("ALLEGRO_PIXEL_FORMAT_ANY_WITH_ALPHA\n");
   if (df ==  3) printf("ALLEGRO_PIXEL_FORMAT_ANY_15_NO_ALPHA\n");
   if (df ==  4) printf("ALLEGRO_PIXEL_FORMAT_ANY_16_NO_ALPHA\n");
   if (df ==  5) printf("ALLEGRO_PIXEL_FORMAT_ANY_16_WITH_ALPHA\n");
   if (df ==  6) printf("ALLEGRO_PIXEL_FORMAT_ANY_24_NO_ALPHA\n");
   if (df ==  7) printf("ALLEGRO_PIXEL_FORMAT_ANY_32_NO_ALPHA\n");
   if (df ==  8) printf("ALLEGRO_PIXEL_FORMAT_ANY_32_WITH_ALPHA\n");
   if (df ==  9) printf("ALLEGRO_PIXEL_FORMAT_ARGB_8888\n");
   if (df == 10) printf("ALLEGRO_PIXEL_FORMAT_RGBA_8888\n");
   if (df == 11) printf("ALLEGRO_PIXEL_FORMAT_ARGB_4444\n");
   if (df == 12) printf("ALLEGRO_PIXEL_FORMAT_RGB_888\n");
   if (df == 13) printf("ALLEGRO_PIXEL_FORMAT_RGB_565\n");
   if (df == 14) printf("ALLEGRO_PIXEL_FORMAT_RGB_555\n");
   if (df == 15) printf("ALLEGRO_PIXEL_FORMAT_RGBA_5551\n");
   if (df == 16) printf("ALLEGRO_PIXEL_FORMAT_ARGB_1555\n");
   if (df == 17) printf("ALLEGRO_PIXEL_FORMAT_ABGR_8888\n");
   if (df == 18) printf("ALLEGRO_PIXEL_FORMAT_XBGR_8888\n");
   if (df == 19) printf("ALLEGRO_PIXEL_FORMAT_BGR_888\n");
   if (df == 20) printf("ALLEGRO_PIXEL_FORMAT_BGR_565\n");
   if (df == 21) printf("ALLEGRO_PIXEL_FORMAT_BGR_555\n");
   if (df == 22) printf("ALLEGRO_PIXEL_FORMAT_RGBX_8888\n");
   if (df == 23) printf("ALLEGRO_PIXEL_FORMAT_XRGB_8888\n");
   if (df == 24) printf("ALLEGRO_PIXEL_FORMAT_ABGR_F32\n");
   if (df == 25) printf("ALLEGRO_PIXEL_FORMAT_ABGR_8888_LE\n");
   if (df == 26) printf("ALLEGRO_PIXEL_FORMAT_RGBA_4444\n");
   if (df == 27) printf("ALLEGRO_PIXEL_FORMAT_SINGLE_CHANNEL_8\n");
   if (df == 28) printf("ALLEGRO_PIXEL_FORMAT_COMPRESSED_RGBA_DXT1\n");
   if (df == 29) printf("ALLEGRO_PIXEL_FORMAT_COMPRESSED_RGBA_DXT3\n");
   if (df == 30) printf("ALLEGRO_PIXEL_FORMAT_COMPRESSED_RGBA_DXT5\n");
}

void mwDisplay::show_display_flags(int flags)
{
   printf("display flags:\n");
   if (flags & ALLEGRO_WINDOWED)                   printf("ALLEGRO_WINDOWED\n");
   if (flags & ALLEGRO_FULLSCREEN)                 printf("ALLEGRO_FULLSCREEN\n");
   if (flags & ALLEGRO_OPENGL)                     printf("ALLEGRO_OPENGL\n");
   if (flags & ALLEGRO_DIRECT3D_INTERNAL)          printf("ALLEGRO_DIRECT3D_INTERNAL\n");
   if (flags & ALLEGRO_RESIZABLE)                  printf("ALLEGRO_RESIZABLE\n");
   if (flags & ALLEGRO_FRAMELESS)                  printf("ALLEGRO_FRAMELESS\n");
   if (flags & ALLEGRO_GENERATE_EXPOSE_EVENTS)     printf("ALLEGRO_GENERATE_EXPOSE_EVENTS\n");
   if (flags & ALLEGRO_OPENGL_3_0)                 printf("ALLEGRO_OPENGL_3_0\n");
   if (flags & ALLEGRO_OPENGL_FORWARD_COMPATIBLE)  printf("ALLEGRO_OPENGL_FORWARD_COMPATIBLE\n");
   if (flags & ALLEGRO_FULLSCREEN_WINDOW)          printf("ALLEGRO_FULLSCREEN_WINDOW\n");
   if (flags & ALLEGRO_MINIMIZED)                  printf("ALLEGRO_MINIMIZED\n");
   if (flags & ALLEGRO_PROGRAMMABLE_PIPELINE)      printf("ALLEGRO_PROGRAMMABLE_PIPELINE\n");
   if (flags & ALLEGRO_GTK_TOPLEVEL_INTERNAL)      printf("ALLEGRO_GTK_TOPLEVEL_INTERNAL\n");
   if (flags & ALLEGRO_MAXIMIZED)                  printf("ALLEGRO_MAXIMIZED\n");
   if (flags & ALLEGRO_OPENGL_ES_PROFILE)          printf("ALLEGRO_OPENGL_ES_PROFILE\n");
}

void mwDisplay::show_display_options()
{
   printf("display options\n");
   printf("ALLEGRO_RED_SIZE:%d\n",               al_get_display_option(display, ALLEGRO_RED_SIZE));
   printf("ALLEGRO_GREEN_SIZE:%d\n",             al_get_display_option(display, ALLEGRO_GREEN_SIZE));
   printf("ALLEGRO_BLUE_SIZE:%d\n",              al_get_display_option(display, ALLEGRO_BLUE_SIZE));
   printf("ALLEGRO_ALPHA_SIZE:%d\n",             al_get_display_option(display, ALLEGRO_ALPHA_SIZE));
   printf("ALLEGRO_RED_SHIFT:%d\n",              al_get_display_option(display, ALLEGRO_RED_SHIFT));
   printf("ALLEGRO_GREEN_SHIFT:%d\n",            al_get_display_option(display, ALLEGRO_GREEN_SHIFT));
   printf("ALLEGRO_BLUE_SHIFT:%d\n",             al_get_display_option(display, ALLEGRO_BLUE_SHIFT));
   printf("ALLEGRO_ALPHA_SHIFT:%d\n",            al_get_display_option(display, ALLEGRO_ALPHA_SHIFT));
   printf("ALLEGRO_ACC_RED_SIZE:%d\n",           al_get_display_option(display, ALLEGRO_ACC_RED_SIZE));
   printf("ALLEGRO_ACC_GREEN_SIZE:%d\n",         al_get_display_option(display, ALLEGRO_ACC_GREEN_SIZE));
   printf("ALLEGRO_ACC_BLUE_SIZE:%d\n",          al_get_display_option(display, ALLEGRO_ACC_BLUE_SIZE));
   printf("ALLEGRO_ACC_ALPHA_SIZE:%d\n",         al_get_display_option(display, ALLEGRO_ACC_ALPHA_SIZE));
   printf("ALLEGRO_STEREO:%d\n",                 al_get_display_option(display, ALLEGRO_STEREO));
   printf("ALLEGRO_AUX_BUFFERS:%d\n",            al_get_display_option(display, ALLEGRO_AUX_BUFFERS));
   printf("ALLEGRO_COLOR_SIZE:%d\n",             al_get_display_option(display, ALLEGRO_COLOR_SIZE));
   printf("ALLEGRO_DEPTH_SIZE:%d\n",             al_get_display_option(display, ALLEGRO_DEPTH_SIZE));
   printf("ALLEGRO_STENCIL_SIZE:%d\n",           al_get_display_option(display, ALLEGRO_STENCIL_SIZE));
   printf("ALLEGRO_SAMPLE_BUFFERS:%d\n",         al_get_display_option(display, ALLEGRO_SAMPLE_BUFFERS));
   printf("ALLEGRO_SAMPLES:%d\n",                al_get_display_option(display, ALLEGRO_SAMPLES));
   printf("ALLEGRO_RENDER_METHOD:%d\n",          al_get_display_option(display, ALLEGRO_RENDER_METHOD));
   printf("ALLEGRO_FLOAT_COLOR:%d\n",            al_get_display_option(display, ALLEGRO_FLOAT_COLOR));
   printf("ALLEGRO_FLOAT_DEPTH:%d\n",            al_get_display_option(display, ALLEGRO_FLOAT_DEPTH));
   printf("ALLEGRO_SINGLE_BUFFER:%d\n",          al_get_display_option(display, ALLEGRO_SINGLE_BUFFER));
   printf("ALLEGRO_SWAP_METHOD:%d\n",            al_get_display_option(display, ALLEGRO_SWAP_METHOD));
   printf("ALLEGRO_COMPATIBLE_DISPLAY:%d\n",     al_get_display_option(display, ALLEGRO_COMPATIBLE_DISPLAY));
   printf("ALLEGRO_UPDATE_DISPLAY_REGION:%d\n",  al_get_display_option(display, ALLEGRO_UPDATE_DISPLAY_REGION));
   printf("ALLEGRO_VSYNC:%d\n",                  al_get_display_option(display, ALLEGRO_VSYNC));
   printf("ALLEGRO_MAX_BITMAP_SIZE:%d\n",        al_get_display_option(display, ALLEGRO_MAX_BITMAP_SIZE));
   printf("ALLEGRO_SUPPORT_NPOT_BITMAP:%d\n",    al_get_display_option(display, ALLEGRO_SUPPORT_NPOT_BITMAP));
   printf("ALLEGRO_SUPPORT_SEPARATE_ALPHA:%d\n", al_get_display_option(display, ALLEGRO_SUPPORT_SEPARATE_ALPHA));
   printf("ALLEGRO_AUTO_CONVERT_BITMAPS:%d\n",   al_get_display_option(display, ALLEGRO_AUTO_CONVERT_BITMAPS));
   printf("ALLEGRO_SUPPORTED_ORIENTATIONS:%d\n", al_get_display_option(display, ALLEGRO_SUPPORTED_ORIENTATIONS));
   printf("ALLEGRO_OPENGL_MAJOR_VERSION:%d\n",   al_get_display_option(display, ALLEGRO_OPENGL_MAJOR_VERSION));
   printf("ALLEGRO_OPENGL_MINOR_VERSION:%d\n",   al_get_display_option(display, ALLEGRO_OPENGL_MINOR_VERSION));
   printf("ALLEGRO_DISPLAY_OPTIONS_COUNT:%d\n",  al_get_display_option(display, ALLEGRO_DISPLAY_OPTIONS_COUNT));
}

void mwDisplay::show_display_orientation()
{
   int dor = al_get_display_orientation(display);
   if (dor ==  0) printf("ALLEGRO_DISPLAY_ORIENTATION_UNKNOWN\n");
   if (dor ==  1) printf("ALLEGRO_DISPLAY_ORIENTATION_0_DEGREES\n");
   if (dor ==  2) printf("ALLEGRO_DISPLAY_ORIENTATION_90_DEGREES\n");
   if (dor ==  4) printf("ALLEGRO_DISPLAY_ORIENTATION_180_DEGREES\n");
   if (dor ==  8) printf("ALLEGRO_DISPLAY_ORIENTATION_270_DEGREES\n");
   if (dor ==  5) printf("ALLEGRO_DISPLAY_ORIENTATION_PORTRAIT\n");
   if (dor == 10) printf("ALLEGRO_DISPLAY_ORIENTATION_LANDSCAPE\n");
   if (dor == 15) printf("ALLEGRO_DISPLAY_ORIENTATION_ALL\n");
   if (dor == 16) printf("ALLEGRO_DISPLAY_ORIENTATION_FACE_UP\n");
   if (dor == 32) printf("ALLEGRO_DISPLAY_ORIENTATION_FACE_DOWN\n");
}

void mwDisplay::show_fullscreen_modes()
{
   printf("available fullscreen modes:\n");
   int nd = al_get_num_display_modes();
   for (int i=0; i<nd; i++)
   {
      ALLEGRO_DISPLAY_MODE dm;
      al_get_display_mode(i, &dm);
      printf("w:%4d h:%4d -- ", dm.width, dm.height);
      printf("refresh rate:%d ", dm.refresh_rate);
      show_pixel_format(dm.format);
   }
}



void mwDisplay::show_var_sizes()
{
   printf("\nVariables used to save selection\n\n"   );

   int level_header[20];

   printf("level header   :%6d\n",  (int)sizeof(level_header)   );
   printf("mLevel.l       :%6d\n",  (int)sizeof(mLevel.l)       );
   printf("mItem.item     :%6d\n",  (int)sizeof(mLevel.mItem.item)     );
   printf("mEnemy.Ef      :%6d\n",  (int)sizeof(mLevel.mEnemy.Ef)      );
   printf("mEnemy.Ei      :%6d\n",  (int)sizeof(mLevel.mEnemy.Ei)      );
   printf("mLift.cur      :%6d\n",  (int)sizeof(mLevel.mLift.cur)      );
   printf("mLift.stp      :%6d\n",  (int)sizeof(mLevel.mLift.stp)      );
   printf("mMessageTextA  :%6d\n",  (int)sizeof(mLevel.mItem.mMessageText.messageTextA) );

   int sz = 0;
   sz+= sizeof(level_header);
   sz+= sizeof(mLevel.l);
   sz+= sizeof(mLevel.mItem.item);
   sz+= sizeof(mLevel.mEnemy.Ef);
   sz+= sizeof(mLevel.mEnemy.Ei);
   sz+= sizeof(mLevel.mLift.cur);
   sz+= sizeof(mLevel.mLift.stp);
   sz+= sizeof(mLevel.mItem.mMessageText.messageTextA);

   printf("---------------:------\n");
   printf("total          :%6d\n",  sz );



   printf("\nVariables used to save levels in pml format\n\n"   );
   printf("mLevel.l       :%6d\n",  (int)sizeof(mLevel.l)       );
   printf("mItem.item     :%6d\n",  (int)sizeof(mLevel.mItem.item)     );
   printf("mEnemy.Ef      :%6d\n",  (int)sizeof(mLevel.mEnemy.Ef)      );
   printf("mEnemy.Ei      :%6d\n",  (int)sizeof(mLevel.mEnemy.Ei)      );
   printf("mLift.cur      :%6d\n",  (int)sizeof(mLevel.mLift.cur)      );
   printf("mLift.stp      :%6d\n",  (int)sizeof(mLevel.mLift.stp)      );
   printf("mMessageTextA  :%6d\n",  (int)sizeof(mLevel.mItem.mMessageText.messageTextA) );

   sz = 0;
   sz+= sizeof(mLevel.l);
   sz+= sizeof(mLevel.mItem.item);
   sz+= sizeof(mLevel.mEnemy.Ef);
   sz+= sizeof(mLevel.mEnemy.Ei);
   sz+= sizeof(mLevel.mLift.cur);
   sz+= sizeof(mLevel.mLift.stp);
   sz+= sizeof(mLevel.mItem.mMessageText.messageTextA);
   printf("---------------:------\n");
   printf("total          :%6d\n",  sz );






   printf("\nVariables used for netgame state exchange\n\n");

   printf("mPlayer.syn                 :%6d\n", (int)sizeof(mLevel.mPlayer.syn)          );
   printf("mEnemy.Ei                   :%6d\n", (int)sizeof(mLevel.mEnemy.Ei)            );
   printf("mEnemy.Ef                   :%6d\n", (int)sizeof(mLevel.mEnemy.Ef)            );
   printf("mItem.item                  :%6d\n", (int)sizeof(mLevel.mItem.item)           );
   printf("mItem.itemf                 :%6d\n", (int)sizeof(mLevel.mItem.itemf)          );
   printf("mLift.cur                   :%6d\n", (int)sizeof(mLevel.mLift.cur)            );
   printf("mLift.stp                   :%6d\n",  (int)sizeof(mLevel.mLift.stp)           );
   printf("mLevel.l                    :%6d\n", (int)sizeof(mLevel.l)                    );
   printf("mShot.p                     :%6d\n", (int)sizeof(mLevel.mShot.p)              );
   printf("mShot.e                     :%6d\n", (int)sizeof(mLevel.mShot.e)              );
   printf("mTriggerEvent.event         :%6d\n", (int)sizeof(mTriggerEvent.event)         );
   printf("mGameState                  :%6d\n", (int)sizeof(mGameState) );
   printf("mMessageTextA               :%6d\n", (int)sizeof(mLevel.mItem.mMessageText.messageTextA) );
   printf("mLevel.area_array           :%6d\n", (int)sizeof(mLevel.area_array) );
   printf("mLevel.data                 :%6d\n", (int)sizeof(mLevel.data) );
   printf("mLevel.overworld_area_array :%6d\n", (int)sizeof(mLevel.overworld_area_array) );
   printf("mGameEvent.last_20          :%6d\n", (int)sizeof(mGameEvent.last_20) );



   sz = 0;
   sz+= sizeof(mLevel.mPlayer.syn);
   sz+= sizeof(mLevel.mEnemy.Ei);
   sz+= sizeof(mLevel.mEnemy.Ef);
   sz+= sizeof(mLevel.mItem.item);
   sz+= sizeof(mLevel.mItem.itemf);
   sz+= sizeof(mLevel.mLift.cur);
   sz+= sizeof(mLevel.mLift.stp);
   sz+= sizeof(mLevel.l);
   sz+= sizeof(mLevel.mShot.p);
   sz+= sizeof(mLevel.mShot.e);
   sz+= sizeof(mTriggerEvent.event);
   sz+= sizeof(mGameState);
   sz+= sizeof(mLevel.mItem.mMessageText.messageTextA);
   sz+= sizeof(mLevel.area_array);
   sz+= sizeof(mLevel.data);
   sz+= sizeof(mLevel.overworld_area_array);
   sz+= sizeof(mGameEvent.last_20);


   printf("----------------------------:------\n");
   printf("total                       :%6d\n",  sz );




   printf("\nVariables used to send info to remote\n\n"   );
   printf("mLevel.mPlayer.syn         :%6d\n", (int)sizeof(mLevel.mPlayer.syn)          );
   printf("mLevel.mPlayer.loc         :%6d\n", (int)sizeof(mLevel.mPlayer.loc)          );
   printf("mGameState          :%6d\n", (int)sizeof(mGameState) );

   sz = 0;
   sz+= sizeof(mLevel.mPlayer.syn);
   sz+= sizeof(mLevel.mPlayer.loc);
   sz+= sizeof(mGameState);

   printf("---------------:------\n");
   printf("total          :%6d\n",  sz );







   printf("\nOther Large Variables\n\n");


   sz = (int)sizeof(mLevel.area_array);
   printf("mLevel.area_array             :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );

   sz = (int)sizeof(mLevel.data);
   printf("mLevel.data                   :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );

   sz = (int)sizeof(mLevel.overworld_area_array);
   printf("mLevel.overworld_area_array   :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );







   sz = (int)sizeof(mLevel.mPlayer.loc);
   printf("mLevel.mPlayer.loc   :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );

   sz = (int)sizeof(mGameMoves.arr);
   printf("game_moves    :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );

   // sz = (int)sizeof(mLog.log_msg);
   // printf("log_msg       :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );
   //
   // sz = (int)sizeof(mLog.log_lines);
   // printf("log_lines     :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );
   //
   // sz = (int)sizeof(mLog.log_lines_int);
   // printf("log_lines_int :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );


   sz = (int)sizeof(mLog.log_types);
   printf("log_types     :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );

   sz = (int)sizeof(mSettings.overlay_grid);
   printf("overlay_grid  :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );

   sz = (int)sizeof(mBottomMessage.filter_event);
   printf("filter_event  :%12d  %9dK  %6dM \n", sz, sz/1000, sz/1000000 );
}




void mwDisplay::show_disp_values(int fs, int disp, int curr, int wind, int full, char *head)
{
   printf("\n%s\n", head);

   if (fs)     printf("fullscreen:%d display_transform_double:%d\n", fullscreen, display_transform_double);

   if (disp)
   {
      int x, y;
      al_get_window_position(display, &x, &y);
      int w = al_get_display_width(display);
      int h = al_get_display_height(display);
      printf(       "disp - x:%4d y:%4d w:%4d h:%4d\n", x, y, w, h);
   }

   if (curr) printf("curr - x:%4d y:%4d w:%4d h:%4d\n", disp_x_curr, disp_y_curr, disp_w_curr, disp_h_curr);
   if (wind) printf("wind - x:%4d y:%4d w:%4d h:%4d\n", disp_x_wind, disp_y_wind, disp_w_wind, disp_h_wind);
   if (full) printf("full - x:%4d y:%4d w:%4d h:%4d\n", disp_x_full, disp_y_full, disp_w_full, disp_h_full);

   //  printf("0:%4d 0:%4d w:%4d h:%4d - scrn\n", 0, 0, mwD.SCREEN_W, mwD.SCREEN_H);
}

void mwDisplay::show_display_adapters()
{
   int num_adapters = al_get_num_video_adapters();
   printf("%d adapters found...\n", num_adapters);

   ALLEGRO_MONITOR_INFO info;
   int i, j;
   for (i=0; i<num_adapters; i++)
   {
      al_get_monitor_info(i, &info);
      printf("Adapter %d: ", i);
      int dpi = al_get_monitor_dpi(i);
      printf("(%d, %d) - (%d, %d) - dpi: %d\n", info.x1, info.y1, info.x2, info.y2, dpi);
      printf("   Available fullscreen display modes:\n");
      for (j=0; j<al_get_num_display_modes(); j++)
      {
         ALLEGRO_DISPLAY_MODE mode;
         al_get_display_mode(j, &mode);
         printf("   Mode %3d: %4d x %4d, %d Hz\n", j, mode.width, mode.height, mode.refresh_rate);
      }
   }
}

void mwDisplay::set_window_title()
{
   al_set_window_title(display, "Purple Martians");

//   char msg[1024];
   // int SW = SCREEN_W;
   // int SH = SCREEN_H;
   // int sw = disp_w_curr;
   // int sh = disp_h_curr;

//   sprintf(msg, "Purple Martians");
//   sprintf(msg, "Purple Martians %s", mLoop.pm_version_string);
//   sprintf(msg, "Purple Martians %s   [%d x %d]", mLoop.pm_version_string, sw, sh);
//   sprintf(msg, "Purple Martians [%d x %d]", sw, sh);
//   sprintf(msg, "Purple Martians %s   S[%d x %d]  A[%d x %d]   [%d]", mLoop.pm_version_string, SW, SH, sw, sh, display_transform_double);

//   al_set_window_title(display, msg);

}

