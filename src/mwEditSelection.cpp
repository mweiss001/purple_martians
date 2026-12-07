#include "pm.h"
#include "mwEditSelection.h"
#include "mwBitmap.h"
#include "mwColor.h"
#include "mwDisplay.h"
#include "mwEditorMain.h"
#include "mwEventQueue.h"
#include "mwLoadSelectionDialog.h"
#include "mwFont.h"
#include "mwHelp.h"
#include "mwInput.h"
#include "mwLevelEditor.h"
#include "mwMiscFnx.h"
#include "mwTriggerEvent.h"
#include "mwWidget.h"


mwEditSelection mEditSelection;

void mwEditSelection::init()
{
   copy_mode = 0;
}





void mwEditSelection::clear_ft_variables()
{
   for (int x=0; x<20; x++) ft_level_header[x] = 0;

   ftLevel.zero_level_data();
}



void mwEditSelection::backup_object_filters()
{
   memcpy(temp_obj_filter, mEditorMain.obj_filter, sizeof(temp_obj_filter));
}


void mwEditSelection::retore_object_filters()
{
   memcpy(mEditorMain.obj_filter, temp_obj_filter, sizeof(temp_obj_filter));
}


void mwEditSelection::set_all_object_filters_on()
{
   for (int i=0; i<5; i++)
      for (int j=0; j<20; j++)
      {
         mEditorMain.obj_filter[i][j][0] = 1;
         mEditorMain.obj_filter[i][j][1] = 1;
      }
}






// copies selection from slev to current level
// loads slev into l2 and uses custom copy from l2 to ft
void mwEditSelection::copy_area_from_l2(int slev, int sx, int sy, int sw, int sh)
{
   //printf("copy_sel_from_level(slev:%d sx:%d sy:%d, sw:%d sh:%d dlev:%d dx:%d dy:%d)\n", slev, sx, sy, sw, sh, dlev, dx, dy);

   // load source level
   if (!l2.load_level_l2(slev)) return;

   // set selection
   mLevelEditor.selection.x1 = sx;
   mLevelEditor.selection.y1 = sy;
   mLevelEditor.selection.x2 = sx+sw-1;
   mLevelEditor.selection.y2 = sy+sh-1;


   // make a copy of the object filters
   backup_object_filters();

   // set all object filters on
   set_all_object_filters_on();




   // fill ft from selection
   fill_ft_variables_from_selection_l2();

   // paste to level
   copy_mode = 1;
   copy_ft_variables_to_level(sx, sy);

   // restore original object filters
   retore_object_filters();
}





// loads slev, copies to ft, loads dlev, pastes ft, saves
void mwEditSelection::copy_sel_from_level(int slev, int sx, int sy, int sw, int sh, int dlev, int dx, int dy, int clear)
{
   //printf("copy_sel_from_level(slev:%d sx:%d sy:%d, sw:%d sh:%d dlev:%d dx:%d dy:%d)\n", slev, sx, sy, sw, sh, dlev, dx, dy);

   // load source level
   if (!mLevel.load_level_by_number(slev, 1, 0)) return;

   // set selection
   mLevelEditor.selection.x1 = sx;
   mLevelEditor.selection.y1 = sy;
   mLevelEditor.selection.x2 = sx+sw-1;
   mLevelEditor.selection.y2 = sy+sh-1;


   // make a copy of the object filters
   backup_object_filters();

   // set all object filters on
   set_all_object_filters_on();



   // fill ft from selection
   fill_ft_variables_from_selection(0);

   // load destination level
   if (!mLevel.load_level_by_number(dlev, 1, 0)) return;

   // clear area
   if (clear == 1) clear_area(dx, dy, dx+ft_level_header[8], dy+ft_level_header[9]);
   if (clear == 2) mLevel.zero_level_data();

   // paste to level
   copy_mode = 1;
   copy_ft_variables_to_level(dx, dy);

   // save level
   mLevel.save_level(dlev);

   // restore original object filters
   retore_object_filters();

}



void mwEditSelection::add_sel_to_level(int lev, const char* sel_file, int x, int y)
{
   // printf("add_sel_to_level(lev:%d, sel_filename:%s, x:%d, y:%d)\n", lev, sel_file, x, y);

   // load level
   if (!mLevel.load_level_by_number(lev, 1, 0)) return;

   // load sel
   if (!load_selection(sel_file)) return;

   // make a copy of the object filters
   backup_object_filters();

   // set all object filters on
   set_all_object_filters_on();

   // clear area
   clear_area(x, y, x+ft_level_header[8], y+ft_level_header[9]);

   // paste to level
   copy_mode = 1;
   copy_ft_variables_to_level(x, y);

   // restore original object filters
   retore_object_filters();

   // save level
   mLevel.save_level(lev);
}



int mwEditSelection::load_selection_prompt()
{
   return mLoadSelectionDialog.run();
//   return 1;
   // char sel_filename[500];
   // sprintf(sel_filename,"sel\\");
   // if (mMiscFnx.mw_file_select("Load Selection", sel_filename, ".sel", 0)) return load_selection(sel_filename);
   // return 0;
}



int mwEditSelection::load_selection(const char* filename)
{
   printf("load_selection(%s)\n", filename);

   FILE *fp = fopen(filename, "rb");
   if (!fp)
   {
      char msg[1024];
      sprintf(msg, "Error opening %s", filename);
      return 0;
   }
   else  // file open !
   {
      clear_ft_variables();

      // read the compressed data
      char cmp[SEL_SIZE];
      fread(cmp, sizeof(cmp), 1, fp);
      fclose(fp);

      // decompress cmp to ft
      char ft[SEL_SIZE];
      uLongf destLen = sizeof(ft);
      uncompress((Bytef*)ft, (uLongf*)&destLen, (Bytef*)cmp, sizeof(cmp));

      // copy to variables
      sel_to_ft(ft);

      // set all lifts to step 0
      ftLevel.mLift.lift_setup();

      draw_fsel();

   }
   return 1;
}

void mwEditSelection::fill_ft_variables_from_selection(int save_to_disk)
{
   bool mirror_x = 0;

   if (mInput.SHFT()) mirror_x = 1;

   clear_ft_variables();


   int eib=0;
   int iib=0;
   int lib=0;
   int x1 = mLevelEditor.selection.x1*20;
   int y1 = mLevelEditor.selection.y1*20;
   int x2 = mLevelEditor.selection.x2*20+20;
   int y2 = mLevelEditor.selection.y2*20+20;
   int bw = mLevelEditor.selection.x2-mLevelEditor.selection.x1;
   int bh = mLevelEditor.selection.y2-mLevelEditor.selection.y1;

   ft_level_header[8] = bw+1;
   ft_level_header[9] = bh+1;


   // blocks
   for (int x=0; x<=bw; x++)
      for (int y=0; y<=bh; y++)
         if ( (x >= 0) && (x < 100) && (y >= 0) && (y < 100) && (mLevelEditor.selection.x1+x >= 0) && (mLevelEditor.selection.x1+x < 100) && (mLevelEditor.selection.y1+y >= 0) && (mLevelEditor.selection.y1+y < 100) )
         {
            int dx = x;
            if (mirror_x) dx = bw-x;

            int block = mLevel.l[mLevelEditor.selection.x1+x][mLevelEditor.selection.y1+y];

            if (mEditorMain.obj_filter[1][1][0])                                         ftLevel.l[dx][y] = block;                      // get block and flags
            if ((!mEditorMain.obj_filter[1][1][0]) && (mEditorMain.obj_filter[1][2][0])) ftLevel.l[dx][y] = block & PM_BTILE_ALL_FLAGS; // get flags only
         }




   // items
   itemIDTranslations.clear();
   for (int b=0; b<500; b++)
   {
      int type = mLevel.mItem.item[b][0];
      int ix = mLevel.mItem.item[b][4];
      int iy = mLevel.mItem.item[b][5];

      if ((type) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ITEM][type][0]) && (ix >= x1) && (ix < x2) && (iy >= y1) && (iy < y2))
      {
         int c = iib++; // destination

         // save link from old item number to new
         itemIDTranslations.push_back({b, c});

         // copy all 16 variables
         for (int y=0; y<16; y++) ftLevel.mItem.item[c][y] = mLevel.mItem.item[b][y];

         // shift x, y (now relative to the selection window ul corner)
         ftLevel.mItem.item[c][5] -= y1;
         ftLevel.mItem.item[c][4] -= x1;
         if (mirror_x) ftLevel.mItem.item[c][4] = bw*20 - ftLevel.mItem.item[c][4];

         if (mLevel.mItem.item_secondary67(mLevel.mItem.item[b][0]))
         {
            ftLevel.mItem.item[c][6] -= x1;
            ftLevel.mItem.item[c][7] -= y1;
            if (mirror_x) ftLevel.mItem.item[c][6] = bw*20 - ftLevel.mItem.item[c][6] - ftLevel.mItem.item[c][8]+20;
         }
         if (type == PM_ITEM_TYPE_MESSAGE) ftLevel.mItem.mMessageText.set_text(c, mLevel.mItem.mMessageText.get_text(b).c_str());
      }
   }
   // change door refs in items
   for (int b=0; b<iib; b++)
      if (ftLevel.mItem.item[b][0] == PM_ITEM_TYPE_DOOR && ftLevel.mItem.item[b][1] != -1) // type linked dest item
      {
         // change link to new door
         for (auto lit : itemIDTranslations)
            if (ftLevel.mItem.item[b][1] == lit.oldItemNumber) ftLevel.mItem.item[b][1] = lit.newItemNumber;
      }



   // enemies
   for (int b=0; b<100; b++) // check for enemies in box
   {
      int type = mLevel.mEnemy.Ei[b][0];
      int ex = mLevel.mEnemy.Ef[b][0];
      int ey = mLevel.mEnemy.Ef[b][1];

      if ((type) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ENEMY][type][0]) && (ex >= x1) && (ex < x2) && (ey >= y1) && (ey < y2))
      {
         //printf("copying enemy:%d to ft\n", b);
         int c = eib++;
         for (int y=0; y<32; y++) ftLevel.mEnemy.Ei[c][y] = mLevel.mEnemy.Ei[b][y];
         for (int y=0; y<16; y++) ftLevel.mEnemy.Ef[c][y] = mLevel.mEnemy.Ef[b][y];

         // shift x, y (now relative to the selection window ul corner)
         ftLevel.mEnemy.Ef[c][0]-= x1;
         ftLevel.mEnemy.Ef[c][1]-= y1;

         if (mirror_x) ftLevel.mEnemy.Ef[c][0] = bw*20 - ftLevel.mEnemy.Ef[c][0];

         if (ftLevel.mEnemy.Ei[c][0] == PM_ENEMY_TYPE_VINEPOD)
         {
            for (int i=3; i<13; i+=2)
            {
               ftLevel.mEnemy.Ei[c][i+0]-= x1;
               ftLevel.mEnemy.Ei[c][i+1]-= y1;
               if (mirror_x)
               {
                  ftLevel.mEnemy.Ei[c][i+0] = bw*20 - ftLevel.mEnemy.Ei[c][i+0];
                  if (i == 11) ftLevel.mEnemy.Ei[c][11] -= ftLevel.mEnemy.Ei[c][13]; // trigger box, add width
               }
            }
         }

         if (ftLevel.mEnemy.Ei[c][0] == PM_ENEMY_TYPE_CLONER)
         {
            ftLevel.mEnemy.Ei[c][15]-= x1;
            ftLevel.mEnemy.Ei[c][16]-= y1;
            ftLevel.mEnemy.Ei[c][17]-= x1;
            ftLevel.mEnemy.Ei[c][18]-= y1;
            if (mirror_x)
            {
               ftLevel.mEnemy.Ei[c][15] = bw*20 - ftLevel.mEnemy.Ei[c][15] - ftLevel.mEnemy.Ei[c][19]+20;
               ftLevel.mEnemy.Ei[c][17] = bw*20 - ftLevel.mEnemy.Ei[c][17] - ftLevel.mEnemy.Ei[c][19]+20;
            }
         }
      }
   }

   // lifts
   liftIDTranslations.clear();
   if (mEditorMain.obj_filter[PM_OBJECT_TYPE_LIFT][1][0])
      for (int b=0; b<NUM_LIFTS; b++) // source, if in selection
         if ((mLevel.mLift.cur[b].active) && (mLevel.mLift.cur[b].x >= x1) && (mLevel.mLift.cur[b].x < x2) && (mLevel.mLift.cur[b].y >= y1) && (mLevel.mLift.cur[b].y < y2))
         {
            int c = lib++; // destination
            ftLevel.mLift.copy_lift_from_other_instance(c, mLevel.mLift, b);

            // save link from old lift number to new
            liftIDTranslations.push_back({b, c});

            // shift x, y of move steps (now relative to the selection window ul corner)
            for (int s=0; s<ftLevel.mLift.cur[c].num_steps; s++)
               if (ftLevel.mLift.stp[c][s].type == PM_LIFT_STEP_TYPE_MOVE)
               {
                  ftLevel.mLift.stp[c][s].x -= x1;
                  ftLevel.mLift.stp[c][s].y -= y1;

                  if (mirror_x) ftLevel.mLift.stp[c][s].x = bw*20 - ftLevel.mLift.stp[c][s].x - ftLevel.mLift.stp[c][s].w+20;

               }
         }

   // change lift refs in items (only trigger and block damage)
   for (int b=0; b<iib; b++)
      if (((ftLevel.mItem.item[b][0] == PM_ITEM_TYPE_TRIGGER) && (ftLevel.mItem.item[b][3] & PM_ITEM_TRIGGER_LIFT_ON)) || ((ftLevel.mItem.item[b][0] == PM_ITEM_TYPE_DAMAGEAREA) && (ftLevel.mItem.item[b][3] & PM_ITEM_DAMAGE_LIFT_ON)))
      {
         // change link to new lift
         for (auto lit : liftIDTranslations)
            if (ftLevel.mItem.item[b][10] == lit.oldLiftNumber) ftLevel.mItem.item[b][10] = lit.newLiftNumber;
      }
   ftLevel.mLift.lift_setup(); // set all lifts to step 0

   ft_level_header[3] = iib; // num_of_items
   ft_level_header[4] = eib; // num_of_enemies
   ft_level_header[5] = lib; // num_of_lifts

   printf("finished copying to ft - i:%d e:%d l:%d\n", iib, eib, lib);

   if (save_to_disk)
   {
      char sel_filename[500];
      al_make_directory("sel"); // create if not already created
      sprintf(sel_filename, "sel\\");
      if (mMiscFnx.mw_file_select("Save Selection", sel_filename, ".sel", 1))
      {
         // put variables in sel
         char sel[SEL_SIZE];
         ft_to_sel(sel);

         // compress sel to cmp
         char cmp[SEL_SIZE];
         uLongf destLen= sizeof(cmp);
         compress2((Bytef*)cmp, (uLongf*)&destLen, (Bytef*)sel, sizeof(sel), -1);
         int cmp_size = destLen;

         // write cmp to file
         FILE *fp = fopen(sel_filename,"wb");
         fwrite(cmp, cmp_size, 1, fp);
         fclose(fp);
      }
   }
}


void mwEditSelection::fill_ft_variables_from_selection_l2()
{
   int eib=0;
   int iib=0;
   int lib=0;
   int x1 = mLevelEditor.selection.x1*20;
   int y1 = mLevelEditor.selection.y1*20;
   int x2 = mLevelEditor.selection.x2*20+20;
   int y2 = mLevelEditor.selection.y2*20+20;

   clear_ft_variables();


   // blocks
   for (int x=0; x<(mLevelEditor.selection.x2-mLevelEditor.selection.x1+1); x++)
      for (int y=0; y<(mLevelEditor.selection.y2-mLevelEditor.selection.y1+1); y++)
         if ( (x >= 0) && (x < 100) && (y >= 0) && (y < 100) && (mLevelEditor.selection.x1+x >= 0) && (mLevelEditor.selection.x1+x < 100) && (mLevelEditor.selection.y1+y >= 0) && (mLevelEditor.selection.y1+y < 100) )
         {
            int block = l2.l[mLevelEditor.selection.x1+x][mLevelEditor.selection.y1+y];
            if (mEditorMain.obj_filter[1][1][0])                                         ftLevel.l[x][y] = block;                      // get block and flags
            if ((!mEditorMain.obj_filter[1][1][0]) && (mEditorMain.obj_filter[1][2][0])) ftLevel.l[x][y] = block & PM_BTILE_ALL_FLAGS; // get flags only
         }

   // items
   itemIDTranslations.clear();
   for (int b=0; b<500; b++)
   {
      int type = l2.mItem.item[b][0];
      int ix = l2.mItem.item[b][4];
      int iy = l2.mItem.item[b][5];

      if ((type) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ITEM][type][0]) && (ix >= x1) && (ix < x2) && (iy >= y1) && (iy < y2))
      {
         int c = iib++; // destination

         // save link from old item number to new
         itemIDTranslations.push_back({b, c});

         // copy all 16 variables
         for (int y=0; y<16; y++) ftLevel.mItem.item[c][y] = l2.mItem.item[b][y];

         // shift x, y (now relative to the selection window ul corner)
         ftLevel.mItem.item[c][4] -= x1;
         ftLevel.mItem.item[c][5] -= y1;

         if (l2.mItem.item_secondary67(l2.mItem.item[b][0]))
         {
            ftLevel.mItem.item[c][6] -= x1;
            ftLevel.mItem.item[c][7] -= y1;
         }
         if (l2.mItem.item[b][0] == PM_ITEM_TYPE_MESSAGE) ftLevel.mItem.mMessageText.set_text(c, l2.mItem.mMessageText.get_text(b).c_str());

      }
   }


   // change door refs in items
   for (int b=0; b<iib; b++)
      if (ftLevel.mItem.item[b][0] == PM_ITEM_TYPE_DOOR && ftLevel.mItem.item[b][1] != 1) // type linked dest item
      {
         // change link to new door
         for (auto lit : itemIDTranslations)
            if (ftLevel.mItem.item[b][1] == lit.oldItemNumber) ftLevel.mItem.item[b][1] = lit.newItemNumber;
      }

   // enemies
   for (int b=0; b<100; b++) // check for enemies in box
   {
      int type = l2.mEnemy.Ei[b][0];
      int ex = l2.mEnemy.Ef[b][0];
      int ey = l2.mEnemy.Ef[b][1];

      if ((type) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ENEMY][type][0]) && (ex >= x1) && (ex < x2) && (ey >= y1) && (ey < y2))
      {
         //printf("copying enemy:%d to ft\n", b);
         int c = eib++;
         for (int y=0; y<32; y++) ftLevel.mEnemy.Ei[c][y] = l2.mEnemy.Ei[b][y];
         for (int y=0; y<16; y++) ftLevel.mEnemy.Ef[c][y] = l2.mEnemy.Ef[b][y];

         // shift x, y (now relative to the selection window ul corner)
         ftLevel.mEnemy.Ef[c][0]-= x1;
         ftLevel.mEnemy.Ef[c][1]-= y1;

         if (ftLevel.mEnemy.Ei[c][0] == PM_ENEMY_TYPE_VINEPOD)
         {
            for (int i=3; i<13; i+=2)
            {
               ftLevel.mEnemy.Ei[c][i+0]-= x1;
               ftLevel.mEnemy.Ei[c][i+1]-= y1;
            }
         }
         if (ftLevel.mEnemy.Ei[c][0] == PM_ENEMY_TYPE_CLONER)
         {
            ftLevel.mEnemy.Ei[c][15]-= x1;
            ftLevel.mEnemy.Ei[c][16]-= y1;
            ftLevel.mEnemy.Ei[c][17]-= x1;
            ftLevel.mEnemy.Ei[c][18]-= y1;
         }
      }
   }

   // lifts
   liftIDTranslations.clear();
   if (mEditorMain.obj_filter[PM_OBJECT_TYPE_LIFT][1][0])
      for (int b=0; b<NUM_LIFTS; b++) // source, if in selection
         if ((l2.mLift.cur[b].active) && (l2.mLift.cur[b].x >= x1) && (l2.mLift.cur[b].x < x2) && (l2.mLift.cur[b].y >= y1) && (l2.mLift.cur[b].y < y2))
         {
            int c = lib++; // destination
            ftLevel.mLift.copy_lift_from_other_instance(c, l2.mLift, b);

            // save link from old lift number to new
            liftIDTranslations.push_back({b, c});

            // shift x, y of move steps (now relative to the selection window ul corner)
            for (int s=0; s<ftLevel.mLift.cur[c].num_steps; s++)
               if (ftLevel.mLift.stp[c][s].type == PM_LIFT_STEP_TYPE_MOVE)
               {
                  ftLevel.mLift.stp[c][s].x -= x1;
                  ftLevel.mLift.stp[c][s].y -= y1;
               }
         }

   // change lift refs in items (only trigger and block damage)
   for (int b=0; b<iib; b++)
      if (((ftLevel.mItem.item[b][0] == PM_ITEM_TYPE_TRIGGER) && (ftLevel.mItem.item[b][3] & PM_ITEM_TRIGGER_LIFT_ON)) || ((ftLevel.mItem.item[b][0] == PM_ITEM_TYPE_DAMAGEAREA) && (ftLevel.mItem.item[b][3] & PM_ITEM_DAMAGE_LIFT_ON)))
      {
         // change link to new lift
         for (auto lit : liftIDTranslations)
            if (ftLevel.mItem.item[b][10] == lit.oldLiftNumber) ftLevel.mItem.item[b][10] = lit.newLiftNumber;
      }

   ft_level_header[3] = iib; // num_of_items
   ft_level_header[4] = eib; // num_of_enemies
   ft_level_header[5] = lib; // num_of_lifts
   ft_level_header[8] =  mLevelEditor.selection.x2-mLevelEditor.selection.x1+1; // width
   ft_level_header[9] =  mLevelEditor.selection.y2-mLevelEditor.selection.y1+1; // height

   printf("finished copying to ft - i:%d e:%d l:%d\n", iib, eib, lib);

   ftLevel.mLift.lift_setup(); // set all lifts to step 0

}



void mwEditSelection::copy_ft_variables_to_level(int qx1, int qy1)
{
   // printf("do fcopy\n");

   int b, c, x, y;
   int x3 = qx1*20;         // dest x
   int y3 = qy1*20;         // dest y

   int erase_out_of_bounds_main = 0;  // 0 = adjust

   int sw = ft_level_header[8];
   int sh = ft_level_header[9];

   // blocks
   for (x=0; x<sw; x++)
      for (y=0; y<sh; y++)
         if ((qx1+x >= 0) && (qx1+x < 100) && (qy1+y >= 0) && (qy1+y < 100))
            set_block_with_flag_filters(qx1+x, qy1+y, ftLevel.l[x][y]);


   // this section is to make any copied pm_event links have new unique pm_events and still linked properly
   int clt[100][5] = { 0 };
   int clt_last = 0; // index
   if (copy_mode != 2) // do not do link translation for move, only copy
   {

      //   clt[0] = obt (2=item, 3=enem, 4=lift)
      //   clt[1] = num
      //   clt[2] = ext (2,3 int var num  4=lift step index
      //   clt[3] = src_ev
      //   clt[4] = dst_ev

      for (b=0; b<500; b++) // iterate items in ft
      {
         int type = ftLevel.mItem.item[b][0];
         if (type == PM_ITEM_TYPE_ORB)
         {
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 10, ftLevel.mItem.item[b][10], clt, clt_last);
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 11, ftLevel.mItem.item[b][11], clt, clt_last);
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 12, ftLevel.mItem.item[b][12], clt, clt_last);
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 13, ftLevel.mItem.item[b][13], clt, clt_last);
         }
         if (type == PM_ITEM_TYPE_TRIGGER)
         {
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 11, ftLevel.mItem.item[b][11], clt, clt_last);
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 12, ftLevel.mItem.item[b][12], clt, clt_last);
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 13, ftLevel.mItem.item[b][13], clt, clt_last);
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 14, ftLevel.mItem.item[b][14], clt, clt_last);
         }
         if (type == PM_ITEM_TYPE_TIMER)
         {
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 12, ftLevel.mItem.item[b][12], clt, clt_last);
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 13, ftLevel.mItem.item[b][13], clt, clt_last);
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 14, ftLevel.mItem.item[b][14], clt, clt_last);
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 15, ftLevel.mItem.item[b][15], clt, clt_last);
         }
         if ((type == PM_ITEM_TYPE_MESSAGE) || (type == PM_ITEM_TYPE_ALTERTILES) || (type == PM_ITEM_TYPE_DAMAGEAREA))
         {
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 1, ftLevel.mItem.item[b][1], clt, clt_last);
         }

         if (type == PM_ITEM_TYPE_START)
         {
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ITEM, b, 9, ftLevel.mItem.item[b][1], clt, clt_last);
         }


      }
      for (b=0; b<100; b++) // iterate enemies in ft
      {
         int type = ftLevel.mEnemy.Ei[b][0];
         if (type == PM_ENEMY_TYPE_CLONER)
         {
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ENEMY, b, 8, ftLevel.mEnemy.Ei[b][8], clt, clt_last);
         }
         if (type == PM_ENEMY_TYPE_VINEPOD)
         {
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ENEMY, b, 18, ftLevel.mEnemy.Ei[b][18], clt, clt_last);
            clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_ENEMY, b, 19, ftLevel.mEnemy.Ei[b][19], clt, clt_last);
         }

      }

      for (b=0; b<ft_level_header[5]; b++) // iterate lifts in ft
         for (y=0; y<ftLevel.mLift.cur[b].num_steps; y++) // iterate lift steps in ft
         {
            int step_type = ftLevel.mLift.stp[b][y].type;
            int step_val  = ftLevel.mLift.stp[b][y].val;
            if ((step_type == PM_LIFT_STEP_TYPE_WAIT_EVENT) || (step_type == PM_LIFT_STEP_TYPE_SEND_EVENT)) clt_last += mTriggerEvent.add_item_link_translation(PM_OBJECT_TYPE_LIFT, b, y, step_val, clt, clt_last);
         }
   }


   // lifts
   liftIDTranslations.clear();
   if (mEditorMain.obj_filter[PM_OBJECT_TYPE_LIFT][1][0])
   {
      for (b=0; b<ft_level_header[5]; b++)
      {
         int l = mLevel.mLift.get_empty_lift();
         if (l > -1)
         {
            int lim = 0;
            mLevel.mLift.copy_lift_from_other_instance(l, ftLevel.mLift, b);

            liftIDTranslations.push_back({b, l});

            for (int s=0; s<mLevel.mLift.cur[l].num_steps; s++) // iterate steps
            {
               if (mLevel.mLift.stp[l][s].type == PM_LIFT_STEP_TYPE_MOVE) // shift move steps
               {
                  // do this because step x and y are int_16
                  int lx = mLevel.mLift.stp[l][s].x + x3;
                  int ly = mLevel.mLift.stp[l][s].y + y3;

                  if (erase_out_of_bounds_main)
                  {
                     if (mMiscFnx.check_limit(lx, 0, 1980)) lim = 1;
                     if (mMiscFnx.check_limit(ly, 0, 1980)) lim = 1;
                  }
                  else // adjust if out of bounds
                  {
                     lx = mMiscFnx.enforce_limit(lx, 0, 1980);
                     ly = mMiscFnx.enforce_limit(ly, 0, 1980);
                  }

                  mLevel.mLift.stp[l][s].x = lx;
                  mLevel.mLift.stp[l][s].y = ly;

               }

               // do link translations
               if (copy_mode != 2) // do not do any link translation for move, only for copy
                  for (int i=0; i<clt_last; i++) // does this lift step have an entry in the clt table?
                     if ((clt[i][0] == PM_OBJECT_TYPE_LIFT) && (clt[i][1] == b) && (clt[i][2] == s)) // found match
                        mLevel.mLift.stp[l][s].val = clt[i][4];  // new event

            }

//            printf("copied lift from ft to level  b:%d l:%d  lim:%d \n", b, l, lim);


            mLevel.mLift.set_lift_to_step(l, 0);
            if (lim) mLevel.mLift.erase_lift(l);
         }
      }
   } // end of if copy lifts

   // enemies
   for (b=0; b<100; b++) // iterate enemies in ft
   {
      int type = ftLevel.mEnemy.Ei[b][0];
      if ((type) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ENEMY][type][0])) // if active attempt to copy this enemy
      {
         //int copied = 0;
         for (c=0; c<100; c++)
         {
            if (mLevel.mEnemy.Ei[c][0] == 0) // found empty
            {
               int lim = 0;
               for (y=0; y<32; y++) mLevel.mEnemy.Ei[c][y] = ftLevel.mEnemy.Ei[b][y]; // copy 32 ints
               for (y=0; y<16; y++) mLevel.mEnemy.Ef[c][y] = ftLevel.mEnemy.Ef[b][y]; // copy 16 floats

               // apply offsets
               mLevel.mEnemy.Ef[c][0] += x3;
               mLevel.mEnemy.Ef[c][1] += y3;


               if (copy_mode != 2) // do not do any link translation for move, only for copy
                  for (int i=0; i<clt_last; i++) // does this enemy have an entry in the clt table?
                     if ((clt[i][0] == 3) && (clt[i][1] == b)) // found index
                        mLevel.mEnemy.Ei[c][clt[i][2]] = clt[i][4];  // new event


               if (erase_out_of_bounds_main)
               {
                  if (mMiscFnx.check_limit(mLevel.mEnemy.Ef[c][0], 0, 1980)) lim = 1;
                  if (mMiscFnx.check_limit(mLevel.mEnemy.Ef[c][1], 0, 1980)) lim = 1;
               }
               else // adjust if out of bounds
               {
                  mLevel.mEnemy.Ef[c][0] = mMiscFnx.enforce_limit(mLevel.mEnemy.Ef[c][0], 0, 1980);
                  mLevel.mEnemy.Ef[c][1] = mMiscFnx.enforce_limit(mLevel.mEnemy.Ef[c][1], 0, 1980);
               }

               if (mLevel.mEnemy.Ei[c][0] == PM_ENEMY_TYPE_VINEPOD)
               {
                  for (int i=3; i<13; i+=2)
                  {
                     mLevel.mEnemy.Ei[c][i+0]+= x3;
                     mLevel.mEnemy.Ei[c][i+1]+= y3;
                  }
               }
               if (mLevel.mEnemy.Ei[c][0] == PM_ENEMY_TYPE_CLONER)
               {
                  mLevel.mEnemy.Ei[c][15]+= x3;
                  mLevel.mEnemy.Ei[c][16]+= y3;
                  mLevel.mEnemy.Ei[c][17]+= x3;
                  mLevel.mEnemy.Ei[c][18]+= y3;
               }
               if (lim)
               {
                  //copied = -1;
                  for (y=0; y<32; y++) mLevel.mEnemy.Ei[c][y] = 0;
                  for (y=0; y<16; y++) mLevel.mEnemy.Ef[c][y] = 0;
               }
               c = 100; // end loop
            } // end of found empty
         }  // end if iterate real enemy array
      } // end of attempt copy
   }
   // items
   for (b=0; b<500; b++)
   {
      int type = ftLevel.mItem.item[b][0];
      if ((type) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ITEM][type][0]))
      {
         for (c=0; c<500; c++) // search for empty place to copy to
         {
            if (mLevel.mItem.item[c][0] == 0) // found empty
            {
               int lim = 0;
               // copy all 16 variables
               for (y=0; y<16; y++)
                  mLevel.mItem.item[c][y] = ftLevel.mItem.item[b][y];

               // mark newly added doors with original item number + 1000
               if (mLevel.mItem.item[c][0] == PM_ITEM_TYPE_DOOR) mLevel.mItem.item[c][15] = 1000 + b;

               // apply offsets
               mLevel.mItem.item[c][4] += x3;
               mLevel.mItem.item[c][5] += y3;

               if (erase_out_of_bounds_main)
               {
                  if (mMiscFnx.check_limit(mLevel.mItem.item[c][4], 0, 1980)) lim = 1;
                  if (mMiscFnx.check_limit(mLevel.mItem.item[c][5], 0, 1980)) lim = 1;
               }
               else // adjust if out of bounds
               {
                  mLevel.mItem.item[c][4] = mMiscFnx.enforce_limit(mLevel.mItem.item[c][4], 0, 1980);
                  mLevel.mItem.item[c][5] = mMiscFnx.enforce_limit(mLevel.mItem.item[c][5], 0, 1980);
               }

               // is this block damage or trigger that has a link to a lift (mItem.item[c][10])
               if (((mLevel.mItem.item[c][0] == PM_ITEM_TYPE_TRIGGER) && (mLevel.mItem.item[c][3] & PM_ITEM_TRIGGER_LIFT_ON)) || ((mLevel.mItem.item[c][0] == PM_ITEM_TYPE_DAMAGEAREA) && (mLevel.mItem.item[c][3] & PM_ITEM_DAMAGE_LIFT_ON)))
               {
                  // change link to new lift
                  for (auto lit : liftIDTranslations)
                     if (mLevel.mItem.item[c][10] == lit.oldLiftNumber) mLevel.mItem.item[c][10] = lit.newLiftNumber;
               }

               if (copy_mode != 2) // only do translations for copy, not move
               {
                  for (int i=0; i<clt_last; i++)                   // does this copy item have an entry in the clt table?
                     if ((clt[i][0] == 2) && (clt[i][1] == b)) // found index of source item table
                     {
                        mLevel.mItem.item[c][clt[i][2]] = clt[i][4];  // new event
                        // printf("new item event!!\n");
                     }
               }

               // also adjust secondary locations
               if (mLevel.mItem.item_secondary67(mLevel.mItem.item[c][0]))
               {
                  mLevel.mItem.item[c][6] += x3;
                  mLevel.mItem.item[c][7] += y3;
               }
               if (mLevel.mItem.item[c][0] == PM_ITEM_TYPE_START)
               {
                  // do something here to prevent exact duplicates
               }
               if (mLevel.mItem.item[c][0] == PM_ITEM_TYPE_MESSAGE)
               {
                  mLevel.mItem.mMessageText.set_text(c, ftLevel.mItem.mMessageText.get_text(b).c_str()); // message
               }

               // limits exceeded; erase
               if (lim)
               {
                  printf("erase:%d\n",c);
                  mLevel.mItem.clear_item(c);
                  //copied = -1;
               }
               c = 500; // end loop
            } // end of found empty
         }  // end if iterate real item array
      } // end of attempt copy
   }

   // fix door links
   // ---------------------------------------------
   itemIDTranslations.clear();

   // add all newly added doors to link translation table with current id
   for (c=0; c<500; c++)
      if (mLevel.mItem.item[c][0] == PM_ITEM_TYPE_DOOR && mLevel.mItem.item[c][15] >= 1000) itemIDTranslations.push_back({mLevel.mItem.item[c][15], c});

   // find all newly added doors that link to something and fix those links
   for (c=0; c<500; c++)
      if (mLevel.mItem.item[c][0] == PM_ITEM_TYPE_DOOR && mLevel.mItem.item[c][15] >= 1000 && mLevel.mItem.item[c][1] != -1)
      {
         for (auto lit : itemIDTranslations)
            if (mLevel.mItem.item[c][1]+1000 == lit.oldItemNumber) mLevel.mItem.item[c][1] = lit.newItemNumber;
      }

   // clear all temporary marks for newly added door
   for (c=0; c<500; c++)
      if (mLevel.mItem.item[c][0] == PM_ITEM_TYPE_DOOR) mLevel.mItem.item[c][15] = 0;


   mLevel.mEnemy.sort_enemy();
   mLevel.mItem.sort_item();

   if (copy_mode == 2) copy_mode = 1; // if move (copy_mode == 2), change to copy (copy_mode == 1)
}


void mwEditSelection::clear_area(int x1, int y1, int x2, int y2)
{
   // blocks
   if (mEditorMain.obj_filter[PM_OBJECT_TYPE_BLOCK][1][0])
      for (int x=x1; x<x2; x++)
         for (int y=y1; y<y2; y++) mLevel.l[x][y]=0;

   // items
   for (int i=0; i<500; i++)
      if ((mLevel.mItem.item[i][0]) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ITEM][mLevel.mItem.item[i][0]][0]))
         if ((mLevel.mItem.item[i][4] >= x1*20) && (mLevel.mItem.item[i][4] < x2*20) && (mLevel.mItem.item[i][5] >= y1*20) && (mLevel.mItem.item[i][5] < y2*20)) mLevel.mItem.clear_item(i);

   // enemies
   for (int e=0; e<100; e++)
      if ((mLevel.mEnemy.Ei[e][0]) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ENEMY][mLevel.mEnemy.Ei[e][0]][0]))
         if ((mLevel.mEnemy.Ef[e][0] >= x1*20) && (mLevel.mEnemy.Ef[e][0] < x2*20) && (mLevel.mEnemy.Ef[e][1] >= y1*20) && (mLevel.mEnemy.Ef[e][1] < y2*20)) mLevel.mEnemy.clear_enemy(e);

   // lifts
   if (mEditorMain.obj_filter[PM_OBJECT_TYPE_LIFT][1][0])
      for (int l=NUM_LIFTS-1; l>=0; l--) // have to iterate backward because erase_lift changes list order
         if (mLevel.mLift.cur[l].active)
            if ((mLevel.mLift.cur[l].x >= x1*20) && (mLevel.mLift.cur[l].x < x2*20) && (mLevel.mLift.cur[l].y >= y1*20) && (mLevel.mLift.cur[l].y < y2*20)) mLevel.mLift.erase_lift(l);

   mLevel.mEnemy.sort_enemy();
   mLevel.mItem.sort_item();
}



void mwEditSelection::set_block_with_flag_filters(int x, int y, int tn)
{
   if ((x>=0) && (x<100) && (y>=0) && (y<100))
   {
      // both blocks and flags
      if ((mEditorMain.obj_filter[1][1][0]) && (mEditorMain.obj_filter[1][2][0]))
      {
         mLevel.l[x][y] = tn;
         return;
      }

      // blocks only
      if ((mEditorMain.obj_filter[1][1][0]) && (!mEditorMain.obj_filter[1][2][0]))
      {
         mLevel.l[x][y] &= ~PM_BTILE_TILENUM_MASK; // clear lower bits
         int tileNum =  tn & PM_BTILE_TILENUM_MASK;
         mLevel.l[x][y] |= tileNum; // merge tileNum
         return;

      }
      // flags only
      if ((!mEditorMain.obj_filter[1][1][0]) && (mEditorMain.obj_filter[1][2][0]))
      {
         mLevel.l[x][y] &= PM_BTILE_TILENUM_MASK; // clear upper bits
         int flags    = tn & ~PM_BTILE_TILENUM_MASK;
         mLevel.l[x][y] |= flags; // merge flags
         return;
      }
   }
}


void mwEditSelection::draw_fsel()
{
   int sw = ft_level_header[8];
   int sh = ft_level_header[9];

   al_destroy_bitmap(ft_bmp);
   ft_bmp = al_create_bitmap(sw*20, sh*20);
   al_set_target_bitmap(ft_bmp);
   al_clear_to_color(al_map_rgba(0,0,0,0));

   // draw blocks
   if (mEditorMain.obj_filter[PM_OBJECT_TYPE_BLOCK][1][0])
   {
      for (int x=0; x<sw; x++)
         for (int y=0; y<sh; y++)
             al_draw_bitmap(mBitmap.tile[ftLevel.l[x][y]& PM_BTILE_TILENUM_MASK], x*20, y*20, 0);
   }

   // set all item positions before drawing
   ftLevel.mItem.set_initial_positons();

   // draw items
   for (int i=0; i<500; i++)
      if ((ftLevel.mItem.item[i][0]) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ITEM][ftLevel.mItem.item[i][0]][0])) ftLevel.mItem.draw_item(i, 1, ftLevel.mItem.item[i][4], ftLevel.mItem.item[i][5]);

   // I would prefer to do it this way, but always on messages crash hard - 20261206
   // if ((ftLevel.mItem.item[i][0]) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ITEM][ftLevel.mItem.item[i][0]][0])) ftLevel.mItem.draw_item(i, 0, 0, 0);


   // draw enemies
   for (int e=0; e<100; e++)
      if ((ftLevel.mEnemy.Ei[e][0]) && (mEditorMain.obj_filter[PM_OBJECT_TYPE_ENEMY][ftLevel.mEnemy.Ei[e][0]][0])) ftLevel.mEnemy.draw_enemy(e, 0, 0, 0);


   // draw lifts
   if (mEditorMain.obj_filter[PM_OBJECT_TYPE_LIFT][1][0])
      for (int l=0; l<ft_level_header[5]; l++)
         ftLevel.mLift.draw_lift(l, mwRect<float>::fromX1Y1WH(ftLevel.mLift.cur[l].x, ftLevel.mLift.cur[l].y, ftLevel.mLift.cur[l].w, ftLevel.mLift.cur[l].h));
}


void mwEditSelection::process_keypress()
{
   if (mInput.key[ALLEGRO_KEY_ESCAPE][0])
   {

      // capture ESC and use it to cancel copy mode, if copy mode active
      // otherwise ESC will pass to void mwLevelEditor::process_keypress()

      if (copy_mode)
      {
         while(mInput.key[ALLEGRO_KEY_ESCAPE][0]) mEventQueue.proc(1);
         copy_mode = 0;
      }
   }

}


void mwEditSelection::process_mouse_on_background()
{
   if (mInput.mouse_b[1][0])
   {
      if (copy_mode)
      {
         while (mInput.mouse_b[1][0]) mEventQueue.proc(1);
         copy_ft_variables_to_level(mLevelEditor.gx, mLevelEditor.gy);
         mLevel.init_level_background();
      }
      else mLevelEditor.get_new_selection("selection"); // get new selection
   }

   if (mInput.mouse_b[2][0])
   {
      // use mouse b2 to cancel copy mode, if copy mode active
      // otherwise use it to go back to main edit

      while (mInput.mouse_b[2][0]) mEventQueue.proc(1);
      if (copy_mode) copy_mode = 0;
      else mLevelEditor.set_mode(1);
   }
}


void mwEditSelection::sel_to_ft(char * b) // for load
{
   int sz = 0, offset = 0;
   sz = sizeof(ft_level_header);        memcpy(ft_level_header,        b+offset, sz); offset += sz;
   sz = sizeof(ftLevel.l);              memcpy(ftLevel.l,              b+offset, sz); offset += sz;
   sz = sizeof(ftLevel.mItem.item);     memcpy(ftLevel.mItem.item,     b+offset, sz); offset += sz;
   sz = sizeof(ftLevel.mEnemy.Ei);      memcpy(ftLevel.mEnemy.Ei,      b+offset, sz); offset += sz;
   sz = sizeof(ftLevel.mEnemy.Ef);      memcpy(ftLevel.mEnemy.Ef,      b+offset, sz); offset += sz;
   sz = sizeof(ftLevel.mLift.cur);      memcpy(ftLevel.mLift.cur,      b+offset, sz); offset += sz;
   sz = sizeof(ftLevel.mLift.stp);      memcpy(ftLevel.mLift.stp,      b+offset, sz); offset += sz;
   sz = sizeof(ftLevel.mItem.mMessageText.messageTextA); memcpy(ftLevel.mItem.mMessageText.messageTextA, b+offset, sz); offset += sz;
   ftLevel.mItem.mMessageText.AtoV();

}

void mwEditSelection::ft_to_sel(char * b) // for save
{
   int sz = 0, offset = 0;
   offset += sz; sz = sizeof(ft_level_header);        memcpy(b+offset, ft_level_header, sz);
   offset += sz; sz = sizeof(ftLevel.l);              memcpy(b+offset, ftLevel.l,       sz);
   offset += sz; sz = sizeof(ftLevel.mItem.item);     memcpy(b+offset, ftLevel.mItem.item,     sz);
   offset += sz; sz = sizeof(ftLevel.mEnemy.Ei);      memcpy(b+offset, ftLevel.mEnemy.Ei,      sz);
   offset += sz; sz = sizeof(ftLevel.mEnemy.Ef);      memcpy(b+offset, ftLevel.mEnemy.Ef,      sz);
   offset += sz; sz = sizeof(ftLevel.mLift.cur);      memcpy(b+offset, ftLevel.mLift.cur,      sz);
   offset += sz; sz = sizeof(ftLevel.mLift.stp);      memcpy(b+offset, ftLevel.mLift.stp,      sz);

   ftLevel.mItem.mMessageText.VtoA();
   offset += sz; sz = sizeof(ftLevel.mItem.mMessageText.messageTextA); memcpy(b+offset, ftLevel.mItem.mMessageText.messageTextA, sz);
}

void mwEditSelection::draw_buttons(int x1, int x2, int &ya, int d)
{
   if (copy_mode)
   {
      if (mWidget.mButton(0,x1,x2, ya, 16,  1,2,0,1,   10, 0, 15, 0, 0, "Paste Selection", d)) copy_mode = 0;
   }
   else
   {
      if (mWidget.mButton(0,x1,x2, ya, 16,  1,2,0,1,   9, 0, 15, 0, 0, "Copy Selection", d))
      {
         copy_mode = 1;
         fill_ft_variables_from_selection(0);
         draw_fsel();
      }
   }
   if (mWidget.mButton(0,x1,x2, ya, 16,  1,2,0,1,   9, 0, 15, 0, 0, "Move Selection", d))
   {
      copy_mode = 2;
      fill_ft_variables_from_selection(0);
      draw_fsel();
      clear_area(mLevelEditor.selection.x1, mLevelEditor.selection.y1, mLevelEditor.selection.x2+1, mLevelEditor.selection.y2+1);
      mLevel.init_level_background();
      al_set_target_backbuffer(mDisplay.display);
   }
   if (mWidget.mButton(0,x1,x2, ya, 16,  1,2,0,1,   9, 0, 15, 0, 0, "Clear Selection", d))
   {
      clear_area(mLevelEditor.selection.x1, mLevelEditor.selection.y1, mLevelEditor.selection.x2+1, mLevelEditor.selection.y2+1);
      mLevel.init_level_background();
      al_set_target_backbuffer(mDisplay.display);
   }
   ya+=8; // spacing between groups

   if (mWidget.mButton(0,x1,x2, ya, 16,  1,2,0,1,   8, 0, 15, 0, 0, "Save To Disk",    d)) fill_ft_variables_from_selection(1);
   if (mWidget.mButton(0,x1,x2, ya, 16,  1,2,0,1,   8, 0, 15, 0, 0, "Load From Disk",  d))
   {
      if (load_selection_prompt()) copy_mode = 1;
   }
}



void mwEditSelection::show_details(int x1, int x2, int &ya, int fc)
{
   int rx1 = mLevelEditor.selection.x1*20;    // source x
   int ry1 = mLevelEditor.selection.y1*20;    // source y
   int rx2 = mLevelEditor.selection.x2*20+20;
   int ry2 = mLevelEditor.selection.y2*20+20;
   int iib=0;
   int eib=0;
   int lib=0;

   // count items in box
   for (int b=0; b<500; b++)
      if ((mLevel.mItem.item[b][0]) && (mEditorMain.obj_filter[2][mLevel.mItem.item[b][0]][0]) && (mLevel.mItem.item[b][4] >= rx1) && (mLevel.mItem.item[b][4] < rx2) && (mLevel.mItem.item[b][5] >= ry1) && (mLevel.mItem.item[b][5] < ry2)) iib++;

   // count enemies in box
   for (int b=0; b<100; b++)
      if ((mLevel.mEnemy.Ei[b][0]) && (mEditorMain.obj_filter[3][mLevel.mEnemy.Ei[b][0]][0]) && (mLevel.mEnemy.Ef[b][0] >= rx1) && (mLevel.mEnemy.Ef[b][0] < rx2) && (mLevel.mEnemy.Ef[b][1] >= ry1) && (mLevel.mEnemy.Ef[b][1] < ry2)) eib++;

   // count lifts in box
   for (int d=0; d<NUM_LIFTS; d++)
      if ((mLevel.mLift.cur[d].active) && (mEditorMain.obj_filter[4][1][0]) && (mLevel.mLift.cur[d].x >= rx1) && (mLevel.mLift.cur[d].x < rx2) && (mLevel.mLift.cur[d].y >= ry1) && (mLevel.mLift.cur[d].y < ry2)) lib++;

   int sx = mLevelEditor.selection.x1;
   int sy = mLevelEditor.selection.y1;
   int sw = mLevelEditor.selection.w + 1;
   int sh = mLevelEditor.selection.h + 1;

   if (copy_mode)
   {
      sx = 0;
      sy = 0;
      sw = ft_level_header[8];
      sh = ft_level_header[9];

      iib = ft_level_header[3];
      eib = ft_level_header[4];
      lib = ft_level_header[5];
   }
   int xc = (x1+x2)/2;
   al_draw_line(x1-1, ya,    x2+1, ya, mColor.pc[fc], 1);
   al_draw_line(x1-1, ya+11, x2+1, ya+11, mColor.pc[fc], 1);
   al_draw_text( mFont.pr8, mColor.pc[15], xc, ya+2,  ALLEGRO_ALIGN_CENTER, "Selection Details");
   ya+=11;
   al_draw_line(x1-1, ya+19, x2+1, ya+19, mColor.pc[fc], 1);
   al_draw_textf(mFont.pr8, mColor.pc[15], xc, ya+2,  ALLEGRO_ALIGN_CENTER, "x:%-2d    y:%-2d", sx, sy);
   al_draw_textf(mFont.pr8, mColor.pc[15], xc, ya+10, ALLEGRO_ALIGN_CENTER, "w:%-2d    h:%-2d", sw, sh);
   ya+=19;
   al_draw_line(x1-1, ya+27, x2+1, ya+27, mColor.pc[fc], 1);
   al_draw_textf(mFont.pr8, mColor.pc[15], xc, ya+2,   ALLEGRO_ALIGN_CENTER, "%d Enemies", eib);
   al_draw_textf(mFont.pr8, mColor.pc[15], xc, ya+10,  ALLEGRO_ALIGN_CENTER, "%d Items",   iib);
   al_draw_textf(mFont.pr8, mColor.pc[15], xc, ya+18,  ALLEGRO_ALIGN_CENTER, "%d Lifts",   lib);
   ya+=35;
}

void mwEditSelection::draw(mwWindow &w)
{
   int d = w.disable_input;
   int x1 = w.rect.x1 + 1;
   int x2 = w.rect.x2 - 1;
   int ya = w.rect.y1 + 2;

   if (mWidget.mButton(0, x2-12, x2-4,   1, ya, 9,    0, 0, 0, 1,   0, 0, 15, 0, 0, "?",    d)) mHelp.help("Edit Selection");
   ya += 14;
   mEditSelection.show_details(x1, x2, ya, w.color);
   mEditSelection.draw_buttons(x1, x2, ya, d);

   // adjust height
   w.rect.setX1Y1X2Y2(w.rect.x1, w.rect.y1, w.rect.x2, ya-1);
}


void mwEditSelection::draw_level_editor_background_overlays(int mouse_on_window)
{
   // show selection
   if (!copy_mode) mLevelEditor.show_selection_rect(mLevelEditor.selection, 14, "selection");

   if (!mouse_on_window)
   {
      if (copy_mode)
      {
         if (ft_bmp)
         {
            al_draw_bitmap(ft_bmp, mLevelEditor.gx*20, mLevelEditor.gy*20, 0);
            mLevelEditor.show_selection_rect(mwRect<int>::fromX1Y1WH(mLevelEditor.gx, mLevelEditor.gy, ft_level_header[8]-1, ft_level_header[9]-1), 10, "paste");
         }
         else copy_mode = 0;
      }
   }
}

