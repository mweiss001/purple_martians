#include "pm.h"
#include "mwLevelEditor.h"

#include "mwBitmap.h"
#include "mwBitmapTools.h"
#include "mwColor.h"
#include "mwDisplay.h"
#include "mwEditorMain.h"
#include "mwEditSelection.h"
#include "mwEventQueue.h"
#include "mwLoadSelectionDialog.h"
#include "mwFont.h"
#include "mwGroupEdit.h"
#include "mwInput.h"
#include "mwLevel.h"
#include "mwLoop.h"
#include "mwMiscFnx.h"
#include "mwObjectViewer.h"
#include "mwScreen.h"
#include "mwSelectionWindow.h"
#include "mwTileEditor.h"
#include "mwTileHelper.h"
#include "mwTileSets.h"
#include "mwWidget.h"

mwLevelEditor mLevelEditor;

void mwLevelEditor::init(int level)
{

   // to keep track of whether a level was successfully loaded
   int level_loaded = 0;

   // if passed level 0 (which should not exist) prompt for level to load
   if (level == 0) level_loaded = mLevel.load_level_file_dialog(); // prompt for level

   // otherwise try to load passed level num
   else level_loaded = mLevel.load_level_by_number(level, 0, 0);

   // if that fails, prompt for level to load
   if (level_loaded == 0) level_loaded = mLevel.load_level_file_dialog(); // prompt for level

   // if a level is not loaded after all that, just quit
   if (level_loaded == 0) return;



   selection.setXYWH(0,0,0,0);
   mLevel.mEnemy.sort_enemy();
   mLevel.mItem.sort_item();
   mInput.initialize();
   init_windows();
}

void mwLevelEditor::init_windows()
{
   mWM.mW[1].index = 1;
   mWM.mW[1].layer = 0;
   mWM.mW[1].active = 1;
   mWM.mW[1].set_pos(100, 100);
   mWM.mW[1].set_size(320, 55);
   mWM.mW[1].set_title("Status Window");
   mWM.mW[1].drawFunction = [this]() { mEditorMain.draw_status_window(mWM.mW[1].rect, mWM.mW[1].disable_input, mWM.mW[1].have_focus); };
   mWM.mW[1].detectMouse  = [this]() { return mEditorMain.status_window_mouse_detect(mWM.mW[1].rect); };
   mWM.mW[1].redrawCallback = []() { mLevelEditor.redraw_callback(); };

   mWM.mW[2].index = 2;
   mWM.mW[2].layer = 1;
   mWM.mW[2].active = 1;
   mWM.mW[2].set_pos(100, 300);
   mWM.mW[2].set_size(322, 100);
   mWM.mW[2].set_title("Selection Window");
   mWM.mW[2].drawFunction = [this]() { mSelectionWindow.draw(mWM.mW[2].rect, mWM.mW[2].disable_input, mWM.mW[2].have_focus); };
   mWM.mW[2].redrawCallback = []() { mLevelEditor.redraw_callback(); };

   mWM.mW[3].init(3, 2, 500, 100, 116, 100, 6, "Filters", 1, 0, 14, 1);
   mWM.mW[3].drawFunction = [this]() { mEditorMain.draw_filter_window(mWM.mW[3]); };
   mWM.mW[3].redrawCallback = []() { mLevelEditor.redraw_callback(); };

   mWM.mW[4].init(4, 3, 700, 100, 160, 250, 6, "Edit Selection", 1, 1, 14, 0);
   mWM.mW[4].drawFunction = [this]() { mEditSelection.draw(mWM.mW[4]); };
   mWM.mW[4].redrawCallback = []() { mLevelEditor.redraw_callback(); };

   mWM.mW[5].init(4, 3, 400, 400, 160, 29, 12, "Group Edit List", 1, 1, 13, 0);
   mWM.mW[5].drawFunction = [this]() { mGroupEdit.draw_list(mWM.mW[5]); };
   mWM.mW[5].redrawCallback = []() { mLevelEditor.redraw_callback(); };

   mWM.mW[6].init(6, 5, 600, 60, 320, 100, 12, "Group Edit Controls", 1, 1, 13, 0);
   mWM.mW[6].drawFunction = [this]() { mGroupEdit.draw_controls(mWM.mW[6]); };
   mWM.mW[6].redrawCallback = []() { mLevelEditor.redraw_callback(); };

   mWM.mW[7].init(6, 5, 200, 60, 300, 300, 13, "Viewer", 1, 1, 13, 0); // Object Viewer
   mWM.mW[7].drawFunction = [this]() { mObjectViewer.draw(mWM.mW[7]); };
   mWM.mW[7].redrawCallback = []() { mLevelEditor.redraw_callback(); };

   mWM.mW[8].init(7, 6, 0, 0, mDisplay.SCREEN_W, BORDER_WIDTH, 0, "Level Editor Top Menu", 0, 0, 0, 0);
   mWM.mW[8].moveable = 0;
   mWM.mW[8].drawFunction = [this]() { mEditorMain.process_menu_bar(mWM.mW[8]); };
   mWM.mW[8].redrawCallback = []() { mLevelEditor.redraw_callback(); };

   mWM.mW[9].init(8, 7, 100, 300, 320, 328, 13, "Tile Helper", 1, 0, 13, 0);
   mWM.mW[9].drawFunction = [this]() { mTileHelper.draw(mWM.mW[9]); };
   mWM.mW[9].redrawCallback = []() { mLevelEditor.redraw_callback(); };
}


// sets zoom so that entire level fits on screen
// adjusts window positions to be to the right of the level
void mwLevelEditor::arrange_windows(int dir)
{
   if (dir == 1)
   {
      float level_size = mDisplay.SCREEN_W - BORDER_WIDTH*2;
      mDisplay.set_scale_factor(level_size/2000, 1);
   }

   if (dir == 0)
   {
      float level_size = mDisplay.SCREEN_H - BORDER_WIDTH*2;
      mDisplay.set_scale_factor(level_size/2000, 1);

      int wx = level_size + BORDER_WIDTH + 10;
      int wy = BORDER_WIDTH + 10;

      // set window positions
      mWM.mW[1].set_pos(wx, wy); // Status Window
      mWM.mW[2].set_pos(wx, wy + 240 ); // Selection Window
      mWM.mW[3].set_pos(wx+330, wy); // Filters
      mWM.mW[4].set_pos(wx, wy ); // Edit Selection
      mWM.mW[5].set_pos(wx, wy ); // Group Edit List
      mWM.mW[6].set_pos(wx, wy+300 ); // Group Edit Controls
      mWM.mW[7].set_pos(wx, wy ); // Object Viewer
      mWM.mW[9].set_pos(wx, wy ); // Tile Helper
   }
}




void mwLevelEditor::set_mode(int new_mode)
{
   mode = new_mode;
   if (!mode) mode = 1;
   if (mode == 1) // edit menu
   {
      mWM.mW[1].active = 1; // status
      mWM.mW[2].active = 1; // select
      mWM.mW[4].active = 0; // selection edit
      mWM.mW[5].active = 0; // ge list
      mWM.mW[6].active = 0; // ge controls
      mWM.mW[7].active = 0; // viewer
      mWM.mW[9].active = 0; // tile helper
   }

   if (mode == 2) // edit selection
   {
      mWM.mW[1].active = 0; // status
      mWM.mW[2].active = 0; // select
      mWM.mW[4].active = 1; // edit selection
      mWM.mW[5].active = 0; // ge list
      mWM.mW[6].active = 0; // ge controls
      mWM.mW[7].active = 0; // viewer
      mWM.mW[9].active = 0; // tile helper
   }
   if (mode == 3) // group edit
   {
      mWM.mW[1].active = 0; // status
      mWM.mW[2].active = 0; // select
      mWM.mW[4].active = 0; // selection edit
      mWM.mW[5].active = 1; // ge list
      mWM.mW[6].active = 1; // ge controls
      mWM.mW[7].active = 0; // viewer
      mWM.mW[9].active = 0; // tile helper
   }
   if (mode == 4) // object viewer
   {
      mWM.mW[1].active = 0; // status
      mWM.mW[2].active = 0; // select
      mWM.mW[4].active = 0; // selection edit
      mWM.mW[5].active = 0; // ge list
      mWM.mW[6].active = 0; // ge controls
      mWM.mW[7].active = 1; // viewer
      mWM.mW[9].active = 0; // tile helper
   }
   if (mode == 9) // tile helper
   {
      mWM.mW[1].active = 0; // status
      mWM.mW[2].active = 0; // select
      mWM.mW[4].active = 0; // selection edit
      mWM.mW[5].active = 0; // ge list
      mWM.mW[6].active = 0; // ge controls
      mWM.mW[7].active = 0; // viewer
      mWM.mW[9].active = 1; // tile helper
   }
}



int mwLevelEditor::loop(int level)
{

   mLoop.level_editor_running = 1;
   al_show_mouse_cursor(mDisplay.display);
   mEventQueue.reset_fps_timer();

   // setup windows and load passed level
   init(level);

   last_level_num_edit = 0;

   if (mLoop.autosave_level_editor_state)
   {
      if (load_mW())
      {
         set_mode(mode);
         selection.setX1Y1X2Y2(selection.x1, selection.y1, selection.x2, selection.y2);
      }
   }

   // if autosave off, or load fails, or load level != current level
   if (last_level_num_edit != level)
   {
      reset_variables_on_level_change();
      set_mode(1);

   }



   mSelectionWindow.init(); // needs to be called after load sprit and after load_mW

   active = 1;

   while (active)
   {
      redraw_background();
      mWM.cycle_windows(0);
      process_mouse();
      process_keypress();
   }

   last_level_num_edit = mLevel.last_level_loaded;

   if (mLoop.autosave_level_editor_state) save_mW();
   mLoop.level_editor_running = 0;
   mLevel.resume_allowed = 0;
   al_hide_mouse_cursor(mDisplay.display);
   return mLevel.last_level_loaded;
}



void mwLevelEditor::process_scrolledge()
{
   int bw = BORDER_WIDTH;
   int swb = mDisplay.SCREEN_W-bw;
   int shb = mDisplay.SCREEN_H-bw;

   if (mInput.mouse_y > shb) mLevel.level_display_region_y+=(mInput.mouse_y - shb)*2; // scroll down
   if (mInput.mouse_x > swb) mLevel.level_display_region_x+=(mInput.mouse_x - swb)*2; // scroll right
   if (mInput.mouse_x < bw)  mLevel.level_display_region_x-=(bw - mInput.mouse_x)*2;  // scroll left
   if (mInput.mouse_y < 4)   mLevel.level_display_region_y-=(4  - mInput.mouse_y)*7;  // scroll up (is different because of menu)

   // find the size of the source screen from actual screen size and scaler
   int SW = (int)( (float)(mDisplay.SCREEN_W - bw *2) / mDisplay.scale_factor_current);
   int SH = (int)( (float)(mDisplay.SCREEN_H - bw *2) / mDisplay.scale_factor_current);
   if (SW > 2000) SW = 2000;
   if (SH > 2000) SH = 2000;
   mLevel.level_display_region_w = SW;
   mLevel.level_display_region_h = SH;

   // correct for edges
   if (mLevel.level_display_region_x < 0)         mLevel.level_display_region_x = 0;
   if (mLevel.level_display_region_y < 0)         mLevel.level_display_region_y = 0;
   if (mLevel.level_display_region_x > (2000-SW)) mLevel.level_display_region_x = 2000-SW;
   if (mLevel.level_display_region_y > (2000-SH)) mLevel.level_display_region_y = 2000-SH;
}



// this function draws a rectangle frame at full scale on level buffer
// used by se, ge and em
void mwLevelEditor::show_selection_rect(mwRect<int> rect, int color, const char * text)
{
   rect.ensure_x1y1_less_than_x2y2();
   rect.multiply(20);
   rect.resize(21, 21);
   rect.enforceLimits(1, 1, 1998, 1998);
   rect.draw_rectangle(mColor.pc[14], 1);
   al_draw_text(mFont.pr8, mColor.pc[color], rect.x1+2, rect.y1-11,  0, text);
}

// this function draws a framed text box at full scale on level buffer, beside the selection
// if offscreen it will reposition to be seen
// used by em tileset drawRect
void mwLevelEditor::show_selection_text(mwRect<int> rect)
{
   rect.ensure_x1y1_less_than_x2y2();
   rect.multiply(20);
   rect.resize(20, 20);

   // translate level block positions (0-99) to x and y positions (0-1999)
   int qx1 = rect.x1;
   int qy1 = rect.y1;
   // int qx2 = rect.x2;
   int qy2 = rect.y2;

   int tw = 280;
   int th = 46;
   if (mTileSets.altTextLine2.size()) th+=20;

   // default is to draw the box underneath, left justified
   int tx1 = qx1;
   int tx2 = tx1 + tw;

   int ty1 = qy2 + 10;
   int ty2 = ty1 + th;

   // if below bottom of level buffer 2000, switch to draw above
   if (ty2 > 1999)
   {
      ty1 = qy1 - th - 10;
      ty2 = ty1 + th;
   }

   // if to the right of level buffer 2000, switch to draw on the left
   if (tx2 > 1999)
   {
      tx1 = qx1 - tw - 10;
      tx2 = tx1 + tw;
   }

   // we could still be off the edge of the screen

   // I would somehow like the position to be on the corner that the mouse is moving

   al_draw_filled_rectangle(tx1, ty1, tx1+tw, ty2, mColor.Black);
   al_draw_rectangle(tx1, ty1, tx1+tw, ty2, mColor.White, 1);
   ty1+=4;

   al_draw_textf(mFont.pr8, mColor.pc[15], tx1+4, ty1,  0, "Tileset Type: %s ", mTileSets.type_name[mTileSets.ts.tileSetType]);
   ty1+=10;

   al_draw_textf(mFont.pr8, mColor.pc[15], tx1+4, ty1,  0, "TileSet Name: %s", mTileSets.ts.name.c_str());
   ty1+=10;

   al_draw_textf(mFont.pr8, mColor.pc[15], tx1+4, ty1,  0, "Mode: %s", mTileSets.altTextLine1.c_str());
   ty1+=10;

   al_draw_textf(mFont.pr8, mColor.pc[13], tx1+4, ty1,  0, "press [1] and [2] to change mode");
   ty1+=10;

   al_draw_textf(mFont.pr8, mColor.pc[15], tx1+4, ty1,  0, "%s", mTileSets.altTextLine2.c_str());
   ty1+=10;

   al_draw_textf(mFont.pr8, mColor.pc[13], tx1+4, ty1,  0, "%s", mTileSets.altTextLine3.c_str());
   ty1+=10;
}


// used by se, ge and em
// mouse b1 is pressed when called, blocks until released
// if preview is set, also call show_selection_text and precess keypresses for alt draw modes
bool mwLevelEditor::get_new_selection(const char* text, bool preview)
{
   // use temp values internally for drag
   int temp_bx1 = gx;
   int temp_by1 = gy;

   // set both corners to initial position
   int temp_bx2 = temp_bx1;
   int temp_by2 = temp_by1;

   while (mInput.mouse_b[1][0])
   {
      // update position
      // get_mouse_position_on_background();
      temp_bx2 = gx;
      temp_by2 = gy;

      // set the real values and correct
      selection.setX1Y1X2Y2(temp_bx1, temp_by1, temp_bx2, temp_by2);
      selection.ensure_x1y1_less_than_x2y2();

      redraw_background(0);
      show_selection_rect(selection, 14, text);

      if (preview)
      {
         show_selection_text(selection);

         mTileSets.altDrawRectModeForceSingle = 0;
         if (mInput.key[ALLEGRO_KEY_S][0]) mTileSets.altDrawRectModeForceSingle = 1;

         if (mInput.key[ALLEGRO_KEY_1][3]) mTileSets.altDrawRectMode++;
         if (mInput.key[ALLEGRO_KEY_2][3]) mTileSets.altDrawRectMode--;

         if (mInput.key[ALLEGRO_KEY_UP   ][3]) mTileSets.altDrawRectModePatternHeight--;
         if (mInput.key[ALLEGRO_KEY_DOWN ][3]) mTileSets.altDrawRectModePatternHeight++;
         if (mInput.key[ALLEGRO_KEY_RIGHT][3]) mTileSets.altDrawRectModePatternWidth++;
         if (mInput.key[ALLEGRO_KEY_LEFT ][3]) mTileSets.altDrawRectModePatternWidth--;

         if (mInput.key[ALLEGRO_KEY_PGUP ][3]) mTileSets.altDrawRectModePatternFill++;
         if (mInput.key[ALLEGRO_KEY_PGDN ][3]) mTileSets.altDrawRectModePatternFill--;

         mTileSets.drawRect(1);
      }
      mLevel.draw_scaled_level_region_to_display();
   }

   if (mInput.key[ALLEGRO_KEY_ESCAPE][0])
   {
      while (mInput.key[ALLEGRO_KEY_ESCAPE][0]) mEventQueue.proc(1);
      return false;
   }
   return true;
}


void mwLevelEditor::process_mouse()
{
   //get_mouse_position_on_background();

   if (!mWM.mouse_on_window)
   {
      if (mode == 1) mEditorMain.process_mouse_on_background();
      if (mode == 2) mEditSelection.process_mouse_on_background();
      if (mode == 3) mGroupEdit.process_mouse_on_background();
      if (mode == 4) mObjectViewer.ov_process_mouse_on_background();
      if (mode == 9) mTileHelper.process_mouse_on_background();
   }
}


void mwLevelEditor::get_mouse_position_on_background()
{
   pos_valid = true;
   if (mWM.mouse_on_window) pos_valid = false;

   // gx, gy in 0-99 scale
   // the mouse position past the border width is how far we are into the scaled level background
   float mx1 = mInput.mouse_x-BORDER_WIDTH;
   float my1 = mInput.mouse_y-BORDER_WIDTH;

   // divide that by bs to get how many blocks we are into the map
   float mx2 = mx1 / (mDisplay.scale_factor_current * 20);
   float my2 = my1 / (mDisplay.scale_factor_current * 20);

   // get block position of WX
   float mx3 = (float)mLevel.level_display_region_x / 20;
   float my3 = (float)mLevel.level_display_region_y / 20;

   // add
   float mx4 = mx3 + mx2;
   float my4 = my3 + my2;

   if (mx4<0 || (int)mx4>99 || my4<0 || (int)my4>99) pos_valid = false;

   // put in final variables with limit check
   gx = mMiscFnx.enforce_limit(mx4, 0, 99);
   gy = mMiscFnx.enforce_limit(my4, 0, 99);

   // hx, hy in 0-1999 scale
   // the mouse position past the border width is how far we are into the scaled level background
   mx1 = mInput.mouse_x-BORDER_WIDTH;
   my1 = mInput.mouse_y-BORDER_WIDTH;

   // scale
   mx2 = mx1 / mDisplay.scale_factor_current;
   my2 = my1 / mDisplay.scale_factor_current;

   // get position of WX
   mx3 = (float)mLevel.level_display_region_x;
   my3 = (float)mLevel.level_display_region_y;

   // add
   mx4 = mx3 + mx2;
   my4 = my3 + my2;

   if (mx4<0 || mx4>1999 || my4<0 || my4>1999) pos_valid = false;

   // put in final variables with limit check
   hx = mMiscFnx.enforce_limit(mx4, 0, 1999);
   hy = mMiscFnx.enforce_limit(my4, 0, 1999);
}


void mwLevelEditor::process_keypress()
{
   if (mode == 2) mEditSelection.process_keypress();
   if (mode == 4) mObjectViewer.process_keypress();

   if (mInput.enable_dev_keyboard_shortcuts)
   {
      if (mInput.key[ALLEGRO_KEY_H][0]) set_mode(9); // tile Helper
      if (mInput.key[ALLEGRO_KEY_Q][3]) mBitmapTools.copy_tiles();
      if (mInput.key[ALLEGRO_KEY_F][3]) mBitmapTools.edit_tile_flags();
      if (mInput.key[ALLEGRO_KEY_E][3])
      {
         mwTileEditor te;
         te.edit_tile(0);
      }
      if (mInput.key[ALLEGRO_KEY_T][3])
      {
         mEditorMain.show_template_overlays = !mEditorMain.show_template_overlays;
         mBitmap.rebuild_bitmaps();
         mLevel.init_level_background();
         al_set_target_backbuffer(mDisplay.display);
      }
   }

   while (mInput.key[ALLEGRO_KEY_ESCAPE][0])
   {
      active = 0;
      mEventQueue.proc(1);
   }
   if (mEditorMain.level_editor_quit_confirmation_dialog && active == 0)
   {
      int ret = exit_level_editor_dialog();
      if (ret == 0) mLevel.save_level(mLevel.last_level_loaded); // save and exit
      if (ret == 2) active = 1; // cancel
   }
}


// when drawing from somewhere else, mode 0 is best,
// calling with this wrapper restores the original mode after
void mwLevelEditor::redraw_background(int temp_mode)
{
   int old_mode = mode;
   mode = temp_mode;
   redraw_background();
   mode = old_mode;
}

int mwLevelEditor::redraw_background()
{
   int drawn = 0;

   get_mouse_position_on_background();

   mEventQueue.proc(1);
   if (mEventQueue.program_update)
   {
      mEventQueue.program_update = 0;
      drawn = 1;

      al_flip_display();

      mColor.process_flash_color();
      mBitmap.update_animation();

      process_scrolledge();
      mDisplay.proc_scale_factor_change();

      mLevel.get_new_background();

      // draw lifts
      if (mEditorMain.obj_filter[4][1][1]) mLevel.mLift.draw_lifts();

      // draw items
      for (int i=0; i<500; i++)
      {
         int type = mLevel.mItem.item[i][0];
         if (type && mEditorMain.obj_filter[2][type][1]) mLevel.mItem.draw_item(i, 0, 0, 0);
      }
      // draw enemies
      for (int e=0; e<100; e++)
      {
         int type = mLevel.mEnemy.Ei[e][0];
         if (type && mEditorMain.obj_filter[3][type][1]) mLevel.mEnemy.draw_enemy(e, 0, 0, 0);
      }

      if (show_gate_info) mLevel.mItem.draw_gate_hover_info(show_gate_info_item, show_gate_info_page);

      if (mode == 1) mEditorMain.draw_level_editor_background_overlays(mWM.mouse_on_window);    // Editor Main
      if (mode == 2) mEditSelection.draw_level_editor_background_overlays(mWM.mouse_on_window); // Edit Selection
      if (mode == 3) mGroupEdit.draw_level_editor_background_overlays(mWM.mouse_on_window);     // Group Edit
      if (mode == 4) mObjectViewer.draw_level_editor_background_overlays(mWM.mouse_on_window);  // Object Viewer
      if (mode == 9) mTileHelper.draw_level_editor_background_overlays(mWM.mouse_on_window);    // Tile Helper
      if (mode) mLevel.draw_scaled_level_region_to_display();
   }
   return drawn;
}


// used by window class to draw while moving or resizing
// also used by:
// groupEdit drag reorder list
// level editor main menu, when blocking
void mwLevelEditor::redraw_callback()
{
   redraw_background(0);
   mLevel.draw_scaled_level_region_to_display();
   mWM.cycle_windows(1); // draw only
}

void mwLevelEditor::save_mW()
{
   // convert window vector to POD window array
   mwWindow w[20];

   // copy only these values
   for (int i = 0; i < (int)mWM.mW.size(); i++)
   {
      w[i].rect   = mWM.mW[i].rect;
      w[i].active = mWM.mW[i].active;
      w[i].layer  = mWM.mW[i].layer;
   }

   int tileSetGroupsVisible[32];
   for (int i = 0; i < 32; i++) tileSetGroupsVisible[i] = mSelectionWindow.tileSetGroups[i].visible;

   FILE *fp = fopen("data/levelEditorWindowGeometry.pm", "wb");
   if (fp)
   {
      fwrite(&w,                                      sizeof(w),                                      1, fp);
      fwrite(&last_level_num_edit,                    sizeof(last_level_num_edit),                    1, fp);
      fwrite(&mode,                                   sizeof(mode),                                   1, fp);

      fwrite(&selection.x1,                           sizeof(selection.x1),                           1, fp);
      fwrite(&selection.y1,                           sizeof(selection.y1),                           1, fp);
      fwrite(&selection.x2,                           sizeof(selection.x2),                           1, fp);
      fwrite(&selection.y2,                           sizeof(selection.y2),                           1, fp);

      fwrite(&tileSetGroupsVisible,                   sizeof(tileSetGroupsVisible),                   1, fp);

      fwrite(&mSelectionWindow.gridline_size,         sizeof(mSelectionWindow.gridline_size),         1, fp);

      fwrite(&mEditorMain.draw_item_type,             sizeof(mEditorMain.draw_item_type),             1, fp);
      fwrite(&mEditorMain.draw_item_num,              sizeof(mEditorMain.draw_item_num),              1, fp);
      fwrite(&mEditorMain.draw_tile_mode,             sizeof(mEditorMain.draw_tile_mode),             1, fp);
      fwrite(&mEditorMain.show_flag_details,          sizeof(mEditorMain.show_flag_details),          1, fp);
      fwrite(&mEditorMain.show_non_default_blocks,    sizeof(mEditorMain.show_non_default_blocks),    1, fp);
      fwrite(&mEditorMain.show_tile_overlays,         sizeof(mEditorMain.show_tile_overlays),         1, fp);

      fwrite(&mObjectViewer.obt,                      sizeof(mObjectViewer.obt),                      1, fp);
      fwrite(&mObjectViewer.num,                      sizeof(mObjectViewer.num),                      1, fp);
      fwrite(&mObjectViewer.viewer_lock,              sizeof(mObjectViewer.viewer_lock),              1, fp);
      fwrite(&mObjectViewer.snap,                     sizeof(mObjectViewer.snap),                     1, fp);
      fwrite(&mLevel.level_display_region_x,          sizeof(mLevel.level_display_region_x),          1, fp);
      fwrite(&mLevel.level_display_region_y,          sizeof(mLevel.level_display_region_y),          1, fp);

      fwrite(&mTileHelper.add_del,                    sizeof(mTileHelper.add_del),                    1, fp);
      fwrite(&mTileHelper.match,                      sizeof(mTileHelper.match),                      1, fp);
      fwrite(&mTileHelper.group,                      sizeof(mTileHelper.group),                      1, fp);
      fwrite(&mTileHelper.mark_overlay,               sizeof(mTileHelper.mark_overlay),               1, fp);

      fwrite(&mTileHelper.replace_mode,               sizeof(mTileHelper.replace_mode),               1, fp);
      fwrite(&mTileHelper.replace_preview,            sizeof(mTileHelper.replace_preview),            1, fp);

      fwrite(&mTileHelper.frame_mode_width,           sizeof(mTileHelper.frame_mode_width),           1, fp);
      fwrite(&mTileHelper.frame_mode_preview,         sizeof(mTileHelper.frame_mode_preview),         1, fp);
      fwrite(&mTileHelper.frames_detected,            sizeof(mTileHelper.frames_detected),            1, fp);
      fwrite(&mTileHelper.frame_sections,             sizeof(mTileHelper.frame_sections),             1, fp);
      fwrite(&mTileHelper.frame_common_tileset,       sizeof(mTileHelper.frame_common_tileset),       1, fp);
      fwrite(&mTileHelper.show_pattern_tools,         sizeof(mTileHelper.show_pattern_tools),         1, fp);
      fwrite(&mTileHelper.show_frame_tools,           sizeof(mTileHelper.show_frame_tools),           1, fp);


      fwrite(&mTileSets.currentTileSet.startIndex,    sizeof(mTileSets.currentTileSet.startIndex),    1, fp);

      fwrite(&mTileHelper.thl,                        sizeof(mTileHelper.thl),                        1, fp);

      fclose(fp);
   }
   else printf("error saving levelEditorWindowGeometry.pm\n");
}


bool mwLevelEditor::load_mW()
{
   // load static window array
   mwWindow w[20];

   int tileSetGroupsVisible[32];


   FILE *fp = fopen("data/levelEditorWindowGeometry.pm", "rb");
   if (fp)
   {
      fread(&w,                                      sizeof(w),                                      1, fp);
      fread(&last_level_num_edit,                    sizeof(last_level_num_edit),                    1, fp);
      fread(&mode,                                   sizeof(mode),                                   1, fp);

      fread(&selection.x1,                           sizeof(selection.x1),                           1, fp);
      fread(&selection.y1,                           sizeof(selection.y1),                           1, fp);
      fread(&selection.x2,                           sizeof(selection.x2),                           1, fp);
      fread(&selection.y2,                           sizeof(selection.y2),                           1, fp);

      fread(&tileSetGroupsVisible,                   sizeof(tileSetGroupsVisible),                   1, fp);

      fread(&mSelectionWindow.gridline_size,         sizeof(mSelectionWindow.gridline_size),         1, fp);

      fread(&mEditorMain.draw_item_type,             sizeof(mEditorMain.draw_item_type),             1, fp);
      fread(&mEditorMain.draw_item_num,              sizeof(mEditorMain.draw_item_num),              1, fp);
      fread(&mEditorMain.draw_tile_mode,             sizeof(mEditorMain.draw_tile_mode),             1, fp);
      fread(&mEditorMain.show_flag_details,          sizeof(mEditorMain.show_flag_details),          1, fp);
      fread(&mEditorMain.show_non_default_blocks,    sizeof(mEditorMain.show_non_default_blocks),    1, fp);
      fread(&mEditorMain.show_tile_overlays,         sizeof(mEditorMain.show_tile_overlays),         1, fp);
      fread(&mObjectViewer.obt,                      sizeof(mObjectViewer.obt),                      1, fp);
      fread(&mObjectViewer.num,                      sizeof(mObjectViewer.num),                      1, fp);
      fread(&mObjectViewer.viewer_lock,              sizeof(mObjectViewer.viewer_lock),              1, fp);
      fread(&mObjectViewer.snap,                     sizeof(mObjectViewer.snap),                     1, fp);
      fread(&mLevel.level_display_region_x,          sizeof(mLevel.level_display_region_x),          1, fp);
      fread(&mLevel.level_display_region_y,          sizeof(mLevel.level_display_region_y),          1, fp);

      fread(&mTileHelper.add_del,                    sizeof(mTileHelper.add_del),                    1, fp);
      fread(&mTileHelper.match,                      sizeof(mTileHelper.match),                      1, fp);
      fread(&mTileHelper.group,                      sizeof(mTileHelper.group),                      1, fp);
      fread(&mTileHelper.mark_overlay,               sizeof(mTileHelper.mark_overlay),               1, fp);
      fread(&mTileHelper.replace_mode,               sizeof(mTileHelper.replace_mode),               1, fp);
      fread(&mTileHelper.replace_preview,            sizeof(mTileHelper.replace_preview),            1, fp);

      fread(&mTileHelper.frame_mode_width,           sizeof(mTileHelper.frame_mode_width),           1, fp);
      fread(&mTileHelper.frame_mode_preview,         sizeof(mTileHelper.frame_mode_preview),         1, fp);
      fread(&mTileHelper.frames_detected,            sizeof(mTileHelper.frames_detected),            1, fp);
      fread(&mTileHelper.frame_sections,             sizeof(mTileHelper.frame_sections),             1, fp);
      fread(&mTileHelper.frame_common_tileset,       sizeof(mTileHelper.frame_common_tileset),       1, fp);

      fread(&mTileHelper.show_pattern_tools,         sizeof(mTileHelper.show_pattern_tools),         1, fp);
      fread(&mTileHelper.show_frame_tools,           sizeof(mTileHelper.show_frame_tools),           1, fp);





      int temp;
      fread(&temp,                                   sizeof(temp),                                   1, fp); // mTileSets.currentTileSet.startIndex
      mTileSets.findTileSetContainingIndex(mTileSets.currentTileSet, temp);

      fread(&mTileHelper.thl,                        sizeof(mTileHelper.thl),                        1, fp);


      fclose(fp);

      // copy only these values back to window vector
      for (int i = 0; i < (int)mWM.mW.size(); i++)
      {
         mWM.mW[i].rect   = w[i].rect;
         mWM.mW[i].active = w[i].active;
         mWM.mW[i].layer  = w[i].layer;
      }

      for (int i=0; i<32; i++) mSelectionWindow.tileSetGroups[i].visible = tileSetGroupsVisible[i];


      // delete after loading so that if it crashes after loading, the next time it runs will be a clean slate
      al_remove_filename("data/levelEditorWindowGeometry.pm");
      return true;
   }
   printf("error loading levelEditorWindowGeometry.pm -- using defaults\n");
   return false;
}

void mwLevelEditor::reset_variables_on_level_change()
{
   // clear all tile helper marks
   for (int x=0; x<100; x++)
      for (int y=0; y<100; y++) mTileHelper.thl[x][y] = 0;
   mEditorMain.draw_item_type = PM_OBJECT_TYPE_BLOCK;
   mEditorMain.draw_item_num = 0;
   mObjectViewer.obt = 0;
   mObjectViewer.num = 0;
   mGroupEdit.clear_obj_list();
}






int mwLevelEditor::exit_level_editor_dialog()
{
   while (mInput.key[ALLEGRO_KEY_ESCAPE][0]) mEventQueue.proc(1);

   al_set_target_backbuffer(mDisplay.display);
   al_show_mouse_cursor(mDisplay.display);

   int quit = 0;
   int ret = 0;

   int w = 200, h = 100;
   int x = (mDisplay.SCREEN_W - w) /2;
   int y = (mDisplay.SCREEN_H - h) /2;

   int xc = x+w/2;
   int xa = xc-84;
   int xb = xc+84;
   int bts = 16;

   while (!quit)
   {
      al_draw_filled_rectangle(x, y, x+w, y+h, mColor.pc[10+128+64]);

      for (int a=0; a<10; a++)
         al_draw_rounded_rectangle(x+a, y+a, x+w-a, y+h-a, 1, 1, mColor.pc[10+a*16], 1);
      al_draw_text(mFont.pr8, mColor.pc[15], xc, y+14, ALLEGRO_ALIGN_CENTER, "Exit Level Editor?");

      int bc = 15;

      int by1 = y+30;

      if (ret == 0) bc = 10;
      else bc = 15;
      if (mWidget.mButton(0, xa, xb,   1, by1, bts-2,    1, 2, 0, 1,   bc, 0, 15, 0, 0, "Save and Exit",   0))  { quit = 1; ret = 0; }
      by1+=bts;
      if (ret == 0) al_draw_rounded_rectangle(xa-1, by1-bts-1, xb+1, by1-1, 2, 2, mColor.pc[10], 2);

      by1+=4;

      if (ret == 1) bc = 10;
      else bc = 15;
      if (mWidget.mButton(0, xa, xb,   1, by1, bts-2,    1, 2, 0, 1,   bc, 0, 15, 0, 0, "Exit Without Saving",   0))  { quit = 1; ret = 1; }
      by1+=bts;
      if (ret == 1) al_draw_rounded_rectangle(xa-1, by1-bts-1, xb+1, by1-1, 2, 2, mColor.pc[10], 2);

      by1+=4;

      if (ret == 2) bc = 10;
      else bc = 15;
      if (mWidget.mButton(0, xa, xb,   1, by1, bts-2,    1, 2, 0, 1,   bc, 0, 15, 0, 0, "Cancel",   0))  { quit = 1; ret = 2; }
      by1+=bts;
      if (ret == 2) al_draw_rounded_rectangle(xa-1, by1-bts-1, xb+1, by1-1, 2, 2, mColor.pc[10], 2);


      mEventQueue.proc(1);
      al_flip_display();

      if (mInput.key[ALLEGRO_KEY_DOWN][0])
      {
         while (mInput.key[ALLEGRO_KEY_DOWN][0]) mEventQueue.proc(1);
         if (++ret > 2) ret = 2;
      }

      if (mInput.key[ALLEGRO_KEY_UP][0])
      {
         while (mInput.key[ALLEGRO_KEY_UP][0]) mEventQueue.proc(1);
         if (--ret < 0) ret = 0;
      }
      if (mInput.key[ALLEGRO_KEY_ENTER][0])
      {
         while (mInput.key[ALLEGRO_KEY_ENTER][0]) mEventQueue.proc(1);
         quit = 1;
      }
      if (mInput.key[ALLEGRO_KEY_ESCAPE][0])
      {
         while (mInput.key[ALLEGRO_KEY_ESCAPE][0]) mEventQueue.proc(1);
         ret = 2; // cancel
         quit = 1;
      }
   }
   //printf("ret:%d\n", ret);
   return ret;
}








