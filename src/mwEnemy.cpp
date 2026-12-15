// mwEnemy.cpp

#include "pm.h"
#include "mwEnemy.h"
#include "mwLog.h"
#include "mwDisplay.h"
#include "mwFont.h"
#include "mwBitmap.h"
#include "mwColor.h"
#include "mwLoop.h"
#include "mwGameEvent.h"
#include "mwLevel.h"
#include "mwDemoRecord.h"








void mwEnemy::init()
{
   fill_strings();

   ovd.clear();

   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 4, 0, 0, "draw boxes", 0, 1000, 99999, -99999});
   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 5, 0, 0, "draw mode", 0, 1000, 99999, -99999});
   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 8, 0, 0, "trigger event", 0, 1000, 99999, -99999});
   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 9, 0, 0, "time to live for created objects", 0, 1000, 99999, -99999});
   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 10, 0, 0, "max num of created objects", 0, 1000, 99999, -99999});
   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 15, 0, 0, "copy box x", 0, 2000, 99999, -99999});
   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 16, 0, 0, "copy box y", 0, 2000, 99999, -99999});
   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 17, 0, 0, "dest box x", 0, 2000, 99999, -99999});
   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 18, 0, 0, "dest box y", 0, 2000, 99999, -99999});
   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 19, 0, 0, "copy box w", 0, 2000, 99999, -99999});
   // ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, 20, 0, 0, "copy box h", 0, 2000, 99999, -99999});



   // for (int i=0; i<32; i++)
   // {
   //    char n[256];
   //    sprintf(n, "Ei[10][%d]", i);
   //
   //    ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_CLONER, 0, i, 0, 0, n, 0, 1000, 99999, -99999});
   // }


   // for (int i=0; i<32; i++)
   // {
   //    char n[256];
   //    sprintf(n, "Ei[][%d]", i);
   //
   //    ovd.push_back({PM_OBJECT_TYPE_ENEMY, PM_ENEMY_TYPE_TRAKBOT, 0, i, 0, 0, n, 0, 1000, 99999, -99999});
   // }






}

void mwEnemy::update_ovd(int object_type, int sub_type, int var_type, int var_num, int val)
{
   auto it = std::find_if(mLevel.mEnemy.ovd.begin(), mLevel.mEnemy.ovd.end(), [object_type, sub_type, var_type, var_num](const object_variable_description& o)
      {
         return o.object_type == object_type && o.sub_type == sub_type && o.var_type == var_type && o.var_num == var_num;
   });

   if (it != mLevel.mEnemy.ovd.end())
   {
      if (it->actual_min > val) it->actual_min = val;
      if (it->actual_max < val) it->actual_max = val;
   }
}






void mwEnemy::draw_enemies()
{
   for (int e=0; e<100; e++)
      if (Ei[e][0])  // if enemy active
         draw_enemy(e, 0, 0, 0);
}


void mwEnemy::draw_enemy(int e, int custom, int cx, int cy)
{
   int type = Ei[e][0];
   int tn = Ei[e][1];

   int draw_flags = 0;
   if (Ei[e][4] == 0) draw_flags = ALLEGRO_FLIP_HORIZONTAL;

   float rot = Ef[e][14];
   float sc =  Ef[e][12];
   float op = Ef[e][10]; // opacity for deathcount

   int x = Ef[e][0];
   int y = Ef[e][1];
   if (custom)
   {
      x = cx;
      y = cy;
   }

   bool invisible = 0;
   if ((Ei[e][2] & PM_ENEMY_FLAG_INVISIBLE) || (Ei[e][2] & PM_ENEMY_FLAG_INVISIBLE_UNTIL_CLONED)) invisible = 1;
   if (mLoop.level_editor_running) invisible = 0;

   if (!invisible)
   {
      bool drawn = false;
      if (type == PM_ENEMY_TYPE_VINEPOD)  drawn = draw_vinepod(e, x, y, custom);
      if (type == PM_ENEMY_TYPE_CLONER)   drawn = draw_cloner(e, x, y, custom);
      if (type == PM_ENEMY_TYPE_CREW)     drawn = draw_crew(e, x, y, custom);
      if (type == 99) // deathcount
      {
         // draw with opacity
         al_draw_tinted_scaled_rotated_bitmap(mBitmap.sprite[tn], al_map_rgba_f(op, op, op, op), 10, 10, x+10, y+10, sc, sc, rot, draw_flags);
         drawn = true;
      }

      if (!drawn) al_draw_scaled_rotated_bitmap(mBitmap.sprite[tn], 10, 10, x+10, y+10, sc, sc, rot, draw_flags);

   }

   // if enemy is expiring show how many seconds it has left
   if ((!mLoop.level_editor_running) && (Ei[e][27])) al_draw_textf(mFont.pixl, mColor.pc[15], x+10, y-10, ALLEGRO_ALIGN_CENTER, "%d", 1 + (Ei[e][27] - 10) / 40);

   if (mLoop.state[1] == PM_PROGRAM_STATE_DEMO_RECORD)
   {
      // show enemy number
      al_draw_textf(mFont.pr8, mColor.pc[15], x+10, y+26, ALLEGRO_ALIGN_CENTER, "%d", e);

      // cannons show extra hits
      if (Ei[e][0] == 2) al_draw_textf(mFont.pr8, mColor.pc[10], x+10, y+10, ALLEGRO_ALIGN_CENTER, "%d", Ei[e][9]);

      // enemy deathloop
      if (Ei[e][0] == 99) al_draw_textf(mFont.pr8, mColor.pc[10], x+10, y+10, ALLEGRO_ALIGN_CENTER, "!"); // dead man walking!
   }





      //      if ((!mLoop.level_editor_running) && (Ei[e][27])) al_draw_textf(mFont.pixl, mColor.pc[15], x+10, y-10, ALLEGRO_ALIGN_CENTER, "%d", 1 + (Ei[e][27] - 10) / 40);


//      if (Ei[e][0] == 5) // jumpworm
//      {
//         // enemy position (add 10 to get the center)
//         int x1 = Ef[e][0];
//         int y1 = Ef[e][1];
//         int x2 = x1 + 20;
//         int y2 = y1 + 20;
//         al_draw_rectangle(x1, y1, x2, y2, mColor.pc[14], 1);
//      }

//      if (Ei[e][0] == 2) // cannon
//      {
//         if (Ei[e][10] > -1)
//         {
//            // enemy position
//            int ex = Ef[e][0] + 10;
//            int ey = Ef[e][1] + 10;
//
//            // targetted player's position
//            int p = Ei[e][10];
//            float px = mPlayer.syn[p].x + 10;
//            float py = mPlayer.syn[p].y + 10;
//
//            // projected players position
//            float px1, py1;
//            mShot.calc_where_player_will_be(e, p, px1, py1);
//
//            al_draw_line(ex, ey, px, py, mColor.pc[15], 0);
//            al_draw_line(ex, ey, px1+10, py1+10, mColor.pc[10], 0);
//         }
//      }




//      if (Ei[e][0] == 3) // archwagon
//      {
//         al_draw_textf(mFont.pr8, mColor.pc[15], EXint+30, EYint+10, 0, "%d", Ei[e][5]);
//      }


//      // flapper debug
//      if (Ei[e][0] == 6) // flapper
//      {
//         int prox = Ei[e][17];
//         int color = 14;        // default color
//         int ex = Ef[e][0]+10;
//         int ey = Ef[e][1]+10;
//         float pi = ALLEGRO_PI;
//
//         float th1 = -pi/4;   // 45 deg
//         float th2 = th1+pi;  // 225 deg
//         float thd = pi / 2;  // 90 deg
//
//         // draw flap height
//         int base =  Ei[e][14]+10;
//         int y1 = base - Ei[e][21];
//         int y2 = base + Ei[e][21];
//
//         al_draw_line(Ef[e][0]-140, base, Ef[e][0]+140, base, mColor.pc[11], 1);
//         al_draw_rectangle(Ef[e][0]-40, y1, Ef[e][0]+40, y2, mColor.pc[11], 1);
//
//         // draw height above player
//         int hab =  Ei[e][20];
//         al_draw_line(Ef[e][0]-40, base+hab, Ef[e][0]+40, base+hab, mColor.pc[12], 1);
//
//         int p = find_closest_player_flapper(e);
//         if (p != -1)
//         {
//            color = 10;
//            mItem.bomb_crosshairs(mPlayer.syn[p].x+10, mPlayer.syn[p].y+10); // mark targetted player
//         }
//         if (Ef[e][2] > 0) al_draw_pieslice(ex, ey, prox, th1, thd, mColor.pc[color], 1);
//         else              al_draw_pieslice(ex, ey, prox, th2, thd, mColor.pc[color], 1);
//      }
//      #endif



//      // trakbot shot trigger pieslice
//      if (Ei[e][0] == 8) // trakbot
//      {
//         int prox = Ei[e][17];
//         int color = 14;        // default color
//         int ex = Ef[e][0]+10;
//         int ey = Ef[e][1]+10;
//         float pi = ALLEGRO_PI;
//         // is any player in range?
//         int p = find_closest_player_trakbot(e);
//         if (p != -1)
//         {
//            color = 10;
//            mItem.bomb_crosshairs(mPlayer.syn[p].x+10, mPlayer.syn[p].y+10); // mark targetted player
//         }
//
//
//         int quad;
//         switch (Ei[e][5]) // mode
//         {
//            case 0: case 5: quad = 1; break; // floor right, lwall up
//            case 1: case 4: quad = 2; break; // rwall up floor left
//            case 2: case 7: quad = 3; break; // ceil left, rwall down
//            case 3: case 6: quad = 4; break; // lwall down, ceil right
//         }
//         if (quad == 1) al_draw_pieslice(ex, ey, prox, -pi/2, pi/2, mColor.pc[color], 0);
//         if (quad == 4) al_draw_pieslice(ex, ey, prox, 0,     pi/2, mColor.pc[color], 0);
//         if (quad == 3) al_draw_pieslice(ex, ey, prox, pi/2,  pi/2, mColor.pc[color], 0);
//         if (quad == 2) al_draw_pieslice(ex, ey, prox, pi,    pi/2, mColor.pc[color], 0);
//      }


}




void mwEnemy::proc_enemy_collision_with_pshot(int e)
{
   // enemy collision box
   float cb = (float) Ei[e][29]; // collision box size
   float x1 = Ef[e][0] - cb;
   float y1 = Ef[e][1] - cb;
   float x2 = Ef[e][0] + cb;
   float y2 = Ef[e][1] + cb;

   for (int c=0; c<50; c++)
      if (m_parent.mShot.p[c].active)
      {
         // shot position
         float x = m_parent.mShot.p[c].x;
         float y = m_parent.mShot.p[c].y;

         // adjust enemy collision box with shot speed
         float cx = fabs(m_parent.mShot.p[c].xinc/2);
         float cy = fabs(m_parent.mShot.p[c].yinc/2);

         if ((x > x1-cx) && (x < x2+cx) && (y > y1-cy) && (y < y2+cy))
         {

            // check if enemy is invincible, and do nothing to shot if it is
            if (is_enemy_invincible(e, 1)) return;


            // cloner and invincible
//            if (Ei[e][0] == PM_ENEMY_TYPE_CLONER && Ei[e][30] == 1) return;

            //printf("hit!\n");
            int p = m_parent.mShot.p[c].player;         // player number of shot
            Ei[e][31] = 1;                     // flag that this enemy got shot
            Ei[e][26] = p;                     // number of player that shot enemy

            int hc = 0; // extra hits to kill (by default 0)
            if (Ei[e][0] == 2) hc = Ei[e][9];


            m_parent.mPlayer.syn[p].stat_enemy_hits++;  // add to number of hits the player has
            mDemoRecord.mark_player_shot_used(p, m_parent.mShot.p[c].active, 1);

            mGameEvent.add(PM_GAME_EVENT_PLAYER_SHOT_ENEMY, 0, 0, p, e, hc, m_parent.mShot.p[c].active);

            m_parent.mShot.p[c].active = 0;             // shot dies


         }
      }
}

void mwEnemy::move_enemies()
{
   double tmr_tally[100][2] = {0};

   num_enemy = 0; // count enemies
   for (int e=0; e<100; e++)
      if (Ei[e][0])
      {
         double t0 = al_get_time();

         int enemy_type = Ei[e][0];

         //num_enemy++; // enemy count
         if (!(Ei[e][2] & PM_ENEMY_FLAG_SKIP_COUNT) && !(Ei[e][2] & PM_ENEMY_FLAG_SKIP_COUNT_UNTIL_CLONED))  num_enemy++; // enemy count


///         if (Ei[e][2] & PM_ENEMY_FLAG_SKIP_COUNT) printf("found enemy:%d  type:%d  with skip_count\n", e, enemy_type);

//         if (Ei[e][2] & PM_ENEMY_FLAG_SKIP_COUNT_UNTIL_CLONED) printf("found enemy:%d  type:%d  with skip_count_until_cloned\n", e, enemy_type);





         if (enemy_type < 50) proc_enemy_collision_with_pshot(e);

         // check for time to live
         int ttl = Ei[e][27];
         if (ttl)
         {
            if (ttl < 11) // start enemy expired sequence
            {
               Ei[e][0] = 66;      // change to different type to prevent use
               Ef[e][4] = 0;       // cant hurt anymore
               Ei[e][29] = 0;      // no collision box
               int sq = 10-ttl;
               Ei[e][1] = mBitmap.zz[5+sq][74];
            }
            if (ttl == 1) Ei[e][0] = 0; // kill instantly
            Ei[e][27]--;
         }


         // check for out of bounds
         if ((Ef[e][0] < 0) || (Ef[e][0] > 1980)) Ei[e][0]=0;
         if ((Ef[e][1] < 0) || (Ef[e][1] > 1980)) Ei[e][0]=0;



         switch (enemy_type)
         {
            case 1:   move_bouncer(e);     break;
            case 2:   move_cannon(e);      break;
            case 3:   move_archwagon(e);   break;
            case 4:   move_blokwalk(e);    break;
            case 5:   move_jumpworm(e);    break;
            case 6:   move_flapper(e);     break;
            case 7:   move_vinepod(e);     break;
            case 8:   move_trakbot(e);     break;
            case 9:   move_cloner(e);      break;
            case 19:  move_crew(e);        break;
            case 99:  enemy_deathcount(e); break;
         }
         tmr_tally[enemy_type][0]++;                  // tally number of enemies of this type
         tmr_tally[enemy_type][1]+= al_get_time()-t0; // tally proc time for enemies of this type
      }

   if (mLog.log_types[LOG_TMR_move_enem].action) // build log entry
   {
      std::string tmp;
      for (int i=0; i<100; i++)
         if (tmr_tally[i][1] > 0)
         {
            char m[256];
            sprintf(m, " m-%s:[%0.4f]", enemy_name[i][1], tmr_tally[i][1]*1000);
            tmp += m;
         }
      tmp += "\n";
      mLog.add_tmr(LOG_TMR_move_enem, tmp.c_str());



//            mLog.log_append_textf(LOG_TMR_move_enem, "m-%s:[%0.4f] ", enemy_name[i][1], tmr_tally[i][1]*1000); // total time per enemy type
//      mLog.log_append_text(LOG_TMR_move_enem, "\n");



      // mLog.add_tmr(LOG_TMR_move_enem, "");
      //  for (int i=0; i<100; i++)
      //     if (tmr_tally[i][1] > 0)
      //        mLog.log_append_textf(LOG_TMR_move_enem, "m-%s:[%0.4f] ", enemy_name[i][1], tmr_tally[i][1]*1000); // total time per enemy type
      //  mLog.log_append_text(LOG_TMR_move_enem, "\n");




   }
}



void mwEnemy::enemy_deathcount(int e)
{
   Ef[e][0] += Ef[e][2]; // xinc
   Ef[e][1] += Ef[e][3]; // yinc

   Ef[e][14] += Ef[e][13]; // rot inc
   Ef[e][12] *= Ef[e][11]; // scale scaler
   Ef[e][10] -= Ef[e][9];  // op dec

   Ei[e][1] = mBitmap.zz[0][ Ei[e][3] ]; // draw current ans shape
   // dec and check countdown timer
   if (--Ei[e][30] < 0) // create bonus
   {
      Ei[e][0] = 0; // kill enemy
      for (int c=0; c<500; c++)
         if (mLevel.mItem.item[c][0] == 0) // find empty item
         {
            for (int y=0; y<16; y++) mLevel.mItem.item[c][y] = 0; // clear item
            mLevel.mItem.item[c][0] = PM_ITEM_TYPE_BONUS;         // type - bonus
            mLevel.mItem.item[c][1] = Ei[e][24];                  // flower shape
            mLevel.mItem.item[c][2] |= PM_ITEM_FLAG_CARRYABLE;
            mLevel.mItem.item[c][6] = 0;                          // bonus type health
            mLevel.mItem.item[c][7] = Ei[e][25];                  // health amount
            mLevel.mItem.item[c][14] = 800;                       // time to live (20s)

            mLevel.mItem.itemf[c][0] = Ef[e][0];
            mLevel.mItem.itemf[c][1] = Ef[e][1];
            mLevel.mItem.itemf[c][2] = 0;
            mLevel.mItem.itemf[c][3] = 0;
            break; // end loop
         }
   }
}

void mwEnemy::enemy_player_hit_proc(int e)
{
   if (--Ei[e][23] < 0) // hit player retrigger
   {
      if (Ei[e][22]) // player hit!
      {
         // set retrigger amount
         Ei[e][23] = 60;

         // get player num
         int p = Ei[e][22]-1;

         // take health
         m_parent.mPlayer.syn[p].health -= Ef[e][4];

         mGameEvent.add(PM_GAME_EVENT_PLAYER_HURT_BY_ENEMY, 0, 0, p, Ei[e][0], 1, Ef[e][4]);

      }
   }
   Ei[e][22] = 0; // clear player hit
}

void mwEnemy::enemy_killed(int e)
{
   Ef[e][2] = 0;       // xinc
   Ef[e][3] = 0;       // yinc

   Ef[e][9]  = .05; // opacity dec
   Ef[e][10] = 1.0; // opacity

   int type = Ei[e][0];
   switch (type)
   {
      case 1: // bouncer
         if (Ei[e][3] == 29) Ei[e][3] = 46;  // new ans
         if (Ei[e][3] == 14) Ei[e][3] = 13;
         Ei[e][30] = 20;    // death_loop_wait;  set delay
         Ei[e][24] = 928;   // health bonus tile
         Ef[e][11] = 1.03;  // scale multiplier
         Ef[e][13] = 0.05;  // rot inc
      break;
      case 2: // cannon
         Ei[e][3]  = 37;    // new ans
         Ei[e][30] = 20;    // death_loop_wait; set delay
         Ei[e][24] = 930;   // health bonus tile
         Ef[e][11] = 1.08;  // scale multiplier
         Ef[e][13] = 0.024; // rot inc
      break;
      case 3: // archwagon
         Ei[e][3]  = 34;    // new ans
         Ei[e][30] = 20;    // death_loop_wait; set delay
         Ei[e][24] = 929;   // health bonus tile
         Ef[e][11] = 1.08;  // scale multiplier
         Ef[e][13] = 0;     // rot inc
      break;
      case 5: // jumpworm
         Ei[e][3]  = 79;    // new ans
         Ei[e][30] = 20;    // death_loop_wait; set delay
         Ei[e][24] = 935;   // health bonus tile
         Ef[e][11] = 0.96;  // scale multiplier
         Ef[e][13] = 0.5;   // rot inc
         Ef[e][3] = -2;     // yinc
      break;
      case 6: // flapper
         Ei[e][3]  = 63;    // new ans
         Ei[e][30] = 20;    // death_loop_wait; set delay
         Ei[e][24] = 933;   // health bonus tile
         Ef[e][11] = 1.04;  // scale multiplier
         Ef[e][13] = 0;     // rot inc
      break;
      case 7: // vinepod
         Ei[e][3]  = 45;    // new ans
         Ei[e][30] = 40;    // death_loop_wait; set delay
         Ei[e][24] = 932;   // health bonus tile
         Ef[e][12] = 2.8;   // initial scale
         Ef[e][11] = 0.94;  // scale multiplier
         Ef[e][13] = 0;     // rot inc
         Ef[e][9]  = .025; // opacity dec
      break;
      case 8: // trakbot
         Ei[e][3]  = 44;    // new ans
         Ei[e][30] = 12;    // death_loop_wait; set delay
         Ei[e][24] = 931;   // health bonus tile
         Ef[e][11] = 1.00;  // scale multiplier
         Ef[e][13] = 0.4;   // rot inc
         Ef[e][9]  = .083;  // opacity dec
      break;
      case 9: // cloner
         Ei[e][3]  = 105;   // new ans
         Ei[e][30] = 40;    // death_loop_wait; set delay
         Ei[e][24] = 934;   // health bonus tile
         Ef[e][11] = 0.98;  // scale multiplier
         Ef[e][13] = 0.2;   // rot inc
      break;
   }

   int hbm = 1;                 // default health bonus multiplier x1
   if (Ei[e][31] == 2) hbm = 2; // explosion x2
   Ei[e][25] *= hbm;            // health bonus amount
   Ei[e][24] += (hbm-1)*32;     // health bonus tile multiplier for diamonds

   Ei[e][0] = 99;      // set type to death loop
   Ef[e][4] = 0;       // can't hurt player anymore
   int na = Ei[e][3];  // new ans
   int dl = Ei[e][30]; // death_loop_wait; set delay

   mBitmap.zz[0][na] = mBitmap.zz[5][na];      // set shape
   mBitmap.zz[1][na] = 0;                      // point to zero
   mBitmap.zz[2][na] = 0;                      // set counter
   mBitmap.zz[3][na] = dl / mBitmap.zz[4][na]; // set ans timer

   mGameEvent.add(PM_GAME_EVENT_PLAYER_KILLED_ENEMY, 0, 0, Ei[e][26], e, type, hbm);
}


/*

-------------------------------------------------------------------------
-------------------------------------------------------------------------
common variables (ones that can't be used by specific types)
by function
-------------------------------------------------------------------------
-------------------------------------------------------------------------

-------------------------------------------------------------------------
-- Variables used in draw
-------------------------------------------------------------------------
Ei[][1] // bitmap
Ei[][2] // common flags
Ei[][3] // animation sequence
Ei[][4] // draw mode (v and h flips)

Ef[][0]  // x
Ef[][1]  // y
Ef[][12] // scale
Ef[][14] // rot

-------------------------------------------------------------------------
-- Variables used in proc_enemy_collision_with_pshot(int e)
-------------------------------------------------------------------------
Ei[][26]  // player number that hit enemy with shot
Ei[][29]  // enemies collision box size
Ei[][31]  // flag that this enemy got shot with shot

Ef[][0] // x
Ef[][1] // y

-------------------------------------------------------------------------
-- Variables used in move_enemies() common
-------------------------------------------------------------------------
Ei[e][27] // time to live
Ei[e][29] // collision box

Ef[e][4] // life dec

-------------------------------------------------------------------------
-- Variables used in enemy_deathcount(int e)
-------------------------------------------------------------------------
Ei[][1]  // draw bitmap
Ei[][3]  // deathcount ans

Ei[][24] // health bonus shape
Ei[][25] // health bonus amount
Ei[][30] // death loop count

Ef[][11]  // scale inc
Ef[][12]  // scale
Ef[][13]  // rot inc
Ef[][14]  // rot

-------------------------------------------------------------------------
-- Variables used in enemy_player_hit_proc(int e)
-------------------------------------------------------------------------
Ei[][22] // player hit flag and player num + 1
Ei[][23] // hit player retrigger

Ef[][4] // life dec

-------------------------------------------------------------------------
-- Variables used in enemy_killed(int e)
-------------------------------------------------------------------------
Ei[][3]  // new ans

Ei[][24] // health bonus shape
Ei[][25] // health bonus amount
Ei[][26] // player num that killed enemy
Ei[][30] // death loop count
Ei[][31] // hit type (shot or bomb)


Ef[][4]  // life dec
Ef[][11] // scale multiplier
Ef[][13] // rot inc


-------------------------------------------------------------------------
-------------------------------------------------------------------------
common variables (ones that can't be used by specific types)
total list
-------------------------------------------------------------------------
-------------------------------------------------------------------------
Ei[][0] = enemy type
Ei[][1] = bitmap
Ei[][2] = flags
Ei[][3] = animation sequenece
Ei[][4] = draw mode (h flip)


Ei[][22] = player hit
Ei[][23] = player hit retrigger
Ei[][24] = health bonus shape
Ei[][25] = health bonus amount
Ei[][26] = used to tell what player killed enemy
Ei[][27] = time to live
Ei[][28] = cloner create id
Ei[][29] = collision box size
Ei[][30] = death loop count
Ei[][31] = flag that this enemy got hit with shot



Ef[][0] =  x
Ef[][1] =  y
Ef[][2] =  xinc
Ef[][3] =  yinc
Ef[][4] =  LIFE decrement

Ef[][11] = scale multiplier
Ef[][12] = scale;
Ef[][13] = rot inc
Ef[][14] = rot




// enemy types
----------------------------------

#define PM_ENEMY_TYPE_BOUNCER    1
#define PM_ENEMY_TYPE_CANNON     2
#define PM_ENEMY_TYPE_ARCHWAGON  3
#define PM_ENEMY_TYPE_BLOCKWALK  4
#define PM_ENEMY_TYPE_JUMPWORM   5
#define PM_ENEMY_TYPE_FLAPPER    6
#define PM_ENEMY_TYPE_VINEPOD    7
#define PM_ENEMY_TYPE_TRAKBOT    8
#define PM_ENEMY_TYPE_CLONER     9
#define PM_ENEMY_TYPE_CREW       19

similar types
1 - Bouncer
2 - Cannon

3  - Archwagon
4  - Block Walker
19 - Crew




[1]--bouncer-----------------------------------------------------------------------------
Ei[][5]  main ans
Ei[][6]  seek ans
Ei[][7]  seek counter
Ei[][8]  seek count
Ef[][5] seek speed

[2]--cannon-----------------------------------------------------------------------------
Ei[][7]   seek counter
Ei[][8]   seek count
Ei[][9]   extra hits to kill
Ei[][10]  targetted player (-1) if none

Ei[][15]  shot retrigger value
Ei[][16]  shot retrigger counter
Ei[][17]  shot prox

Ef[][5]  seek speed
Ef[][7]  shot speed
Ef[][12] scale
Ef[][14] rot


[3] - Archwagon -----------------------------------------------------------------------------
Ei[][3]   ans (2=wagon with arrow, 3=empty wagon)
Ei[][15]  shot retrigger value
Ei[][16]  shot retrigger count
Ei[][17]  shot prox
Ef[][7]  shot speed

[4]--BlokWalk-----------------------------------------------------------------------------

[3][4]--Archwagon BlokWalk Common --------------------------------------------------------
Ei[][2]   direction (0=left, 1=right)
Ei[][5]   jump/fall -160 max jump, 160 max fall
Ei[][6]   jump wait (0=none)
Ei[][7]   jump when player above
Ei[][8]   follow(0) or bounce(1)
Ei[][10]  turn before hole
Ei[][11]  jump before hole
Ei[][12]  jump before wall
Ef[][2]  y speed
Ef[][6]  x speed


[5]--jumpworm-----------------------------------------------------------------------------
Ei[][1]   tile to draw
Ei[][2]   direction (0=left, 1=right)
Ei[][4]   ground speed divider

Ei[][5]   jump/fall -160 max jump, 160 max fall
Ei[][6]   jump wait (0=none)
Ei[][7]   jump when player above
Ei[][8]   wall jump boost (0=none, 160=max)
Ei[][10]  turn before hole
Ei[][11]  jump before hole
Ei[][12]  jump before wall

Ei[][13]  change dir on next cycle 0
Ei[][14]  cycle offset

Ef[][2]  y speed
Ef[][6]  x speed when jumping


[6]--flapper-----------------------------------------------------------------------------
Ei[][14] base yo for debug drawing
Ei[][15] shot retrigger time
Ei[][16] shot retrigger counter
Ei[][17] prox width
Ei[][18] prox height
Ei[][19] prox depth

Ei[][20] height above player
Ei[][21] flap height

Ef[][5] max x speed
Ef[][6] x accel
Ef[][7] shot speed


Ef[][8] flap offset for next loop
Ef[][9] flap speed counter
Ef[][10] flap speed inc

[7]--vinepod-----------------------------------------------------------------------------


Ei[][3]  = x initial position
Ei[][4]  = y initial position
Ei[][5]  = x control point 1
Ei[][6]  = y control point 1
Ei[][7]  = x control point 2
Ei[][8]  = y control point 2
Ei[][9]  = x extended position
Ei[][10] = y extended position

Ei[][11] = trigger box x1
Ei[][12] = trigger box y1
Ei[][13] = trigger box x2
Ei[][14] = trigger box y2

Ei[][15] = mode
Ei[][16] = sequence counter
Ei[][17] = sequence limit
Ei[][18] = wait count
Ei[][19] = wait limit

Ei[][20] = flags
Ei[][21] = unused








[8]--trakbot-----------------------------------------------------------------------------
Ei[][1]  shape
Ei[][3]  base animation seq (17=trakbot with shot, 18=trakbot without shot)
Ei[][4]  draw mode (h flip)
Ei[][5]  mode
Ei[][6]  fall 160 max fall
Ei[][7]  drop mode(0=no, 1=yes)
Ei[][8]  twirling counter
Ei[][15] shoot holdoff value
Ei[][16] shoot holdoff counter
Ei[][17] shot prox
Ei[][20] rot





Ef[][7] shot speed

[9]--cloner-----------------------------------------------------------------------------
Ei[][4]  draw boxes (0 = none) (1 = source) (2 = dest) (3 = both)
Ei[][5]  draw mode (0 = hidden, 1 = static shape, 2 = static ans, 3 = follow event timer
Ei[][8]  trigger event
Ei[][9]  time to live for created objects
Ei[][10] max num of created objects
Ei[e][15] = copy box x
Ei[e][16] = copy box y
Ei[e][17] = dest box x
Ei[e][18] = dest box y
Ei[e][19] = copy box width
Ei[e][20] = copy box height



*/
