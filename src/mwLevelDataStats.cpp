// mwLevelDataStats.cpp

#include "pm.h"
#include "mwLevel.h"
#include "mwFont.h"
#include "mwBitmap.h"
#include "mwColor.h"
#include "mwMiscFnx.h"
#include "mwDisplay.h"


// erase tally stats for area
void mwLevel::clear_tally_area(int area)
{
   overworld_area_array[area].status = 0;
   overworld_area_array[area].num_levels_total = 0;
   overworld_area_array[area].num_levels_complete = 0;
   overworld_area_array[area].num_levels_coin_complete = 0;
   overworld_area_array[area].num_levels_perfect = 0;
   overworld_area_array[area].min_respawns = 0;
   overworld_area_array[area].max_coins_collected = 0;
   overworld_area_array[area].tot_coins = 0;
   overworld_area_array[area].min_enemies_left = 0;
   overworld_area_array[area].max_enemies_killed = 0;
   overworld_area_array[area].times_played = 0;
   overworld_area_array[area].times_beat = 0;
   overworld_area_array[area].times_quit = 0;
   overworld_area_array[area].time_par = 0;
   overworld_area_array[area].time_best = 0;
   overworld_area_array[area].time_best_all_coins = 0;
   overworld_area_array[area].time_worst = 0;
   overworld_area_array[area].time_average = 0;
   overworld_area_array[area].time_total = 0;
}


// add one tally area to another (used for grand totals)
void mwLevel::add_tally_area(int area1, int area2)
{
   overworld_area_array[area1].num_levels_total                += overworld_area_array[area2].num_levels_total;
   overworld_area_array[area1].num_levels_complete             += overworld_area_array[area2].num_levels_complete;
   overworld_area_array[area1].num_levels_coin_complete        += overworld_area_array[area2].num_levels_coin_complete;
   overworld_area_array[area1].num_levels_perfect              += overworld_area_array[area2].num_levels_perfect;
   overworld_area_array[area1].min_respawns                    += overworld_area_array[area2].min_respawns;
   overworld_area_array[area1].max_coins_collected             += overworld_area_array[area2].max_coins_collected;
   overworld_area_array[area1].tot_coins                       += overworld_area_array[area2].tot_coins;
   overworld_area_array[area1].min_enemies_left                += overworld_area_array[area2].min_enemies_left;
   overworld_area_array[area1].max_enemies_killed              += overworld_area_array[area2].max_enemies_killed;
   overworld_area_array[area1].times_played                    += overworld_area_array[area2].times_played;
   overworld_area_array[area1].times_beat                      += overworld_area_array[area2].times_beat;
   overworld_area_array[area1].times_quit                      += overworld_area_array[area2].times_quit;
   overworld_area_array[area1].time_par                        += overworld_area_array[area2].time_par;
   overworld_area_array[area1].time_best                       += overworld_area_array[area2].time_best;
   overworld_area_array[area1].time_best_all_coins             += overworld_area_array[area2].time_best_all_coins;
   overworld_area_array[area1].time_worst                      += overworld_area_array[area2].time_worst;
   overworld_area_array[area1].time_average                    += overworld_area_array[area2].time_average;
   overworld_area_array[area1].time_total                      += overworld_area_array[area2].time_total;

   // set status to the lower of the 2 values
   if (overworld_area_array[area2].status < overworld_area_array[area1].status) overworld_area_array[area1].status = overworld_area_array[area2].status;
}

// tally a single level in an area
void mwLevel::tally_level(int area, int lev)
{
   overworld_area_array[area].times_played        += data[lev].times_played;
   overworld_area_array[area].tot_coins           += data[lev].tot_coins;
   overworld_area_array[area].max_coins_collected += data[lev].max_coins_collected;
   overworld_area_array[area].min_respawns        += data[lev].min_respawns;
   overworld_area_array[area].max_enemies_killed  += data[lev].max_enemies_killed;
   overworld_area_array[area].time_par            += data[lev].time_par;
   overworld_area_array[area].time_best           += data[lev].time_best;
   overworld_area_array[area].time_total          += data[lev].time_total;
   overworld_area_array[area].times_beat          += data[lev].times_beat;
   overworld_area_array[area].times_quit          += data[lev].times_quit;
   overworld_area_array[area].time_best_all_coins += data[lev].time_best_all_coins;
   overworld_area_array[area].min_enemies_left    += data[lev].min_enemies_left;

   // total levels
   overworld_area_array[area].num_levels_total++;

   // complete levels
   if (data[lev].status > 1) overworld_area_array[area].num_levels_complete++;

   // coin complete levels
   if (data[lev].status > 2) overworld_area_array[area].num_levels_coin_complete++;

   // perfect levels
   if (data[lev].status > 3) overworld_area_array[area].num_levels_perfect++;


   // default status: ready
   overworld_area_array[area].status = 1;

   int num_levels = overworld_area_array[area].num_levels_total;

   // complete
   if (overworld_area_array[area].num_levels_complete >= num_levels) overworld_area_array[area].status = 2;

   // coin complete
   if (overworld_area_array[area].num_levels_coin_complete >= num_levels) overworld_area_array[area].status = 3;

   // perfect
   if (overworld_area_array[area].num_levels_perfect >= num_levels) overworld_area_array[area].status = 4;
}

// iterate all level in an area and tally them
void mwLevel::tally_area(int area)
{
   clear_tally_area(area);

   for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
      if (area_array[i][1] == area) tally_level(area, area_array[i][0]);
}





void mwLevel::show_level_stats_row(int area, int i, int x1, int x2, int draw, int &max_x, int &y)
{
   char msg[80];

   // running x position
   int x = x1;

   // vertical_line_index
   vli = 0;

   // print to console
   // bool print = 0;
   //
   // int level_stats_print_to_console = 0;


   bool print_level_name = 0;
   bool print_level_status = 0;
   bool print_purple_coins = 0;
   bool print_best_time = 0;
   bool print_coin_time = 0;
   bool print_enemies_left = 0;
   bool print_par_time = 0;
   bool print_min_deaths = 0;
   bool print_max_kills = 0;
   bool print_times_played = 0;
   bool print_time_played = 0;
   bool print_worst_time = 0;
   bool print_average_time = 0;
   bool print_times_beat = 0;
   bool print_times_quit = 0;
   bool print_time_played_frames = 0;

   if (level_stats_print_to_console)
   {
      print_level_name = 1;
      print_level_status = 1;
      print_purple_coins = 1;
      print_best_time = 0;
      print_coin_time = 1;
      print_enemies_left = 0;
      print_par_time = 0;
      print_min_deaths = 0;
      print_max_kills = 0;
      print_times_played = 0;
      print_time_played = 0;
      print_worst_time = 0;
      print_average_time = 0;
      print_times_beat = 0;
      print_times_quit = 0;
      print_time_played_frames = 1;
   }

   bool show_level_name = 1;
   bool show_level_status = 1;
   bool show_purple_coins = 1;
   bool show_best_time = 1;
   bool show_coin_time = 1;
   bool show_par_time = 1;
   bool show_min_deaths = 0;
   bool show_max_kills = 0;
   bool show_times_played = 0;
   bool show_time_played = 0;
   bool show_worst_time = 0;
   bool show_average_time = 0;
   bool show_times_beat = 0;
   bool show_times_quit = 0;
   bool show_enemies_left = 0;

   if (row_type == 1) // all columns
   {
      show_level_name = 1;
      show_level_status = 1;
      show_purple_coins = 1;
      show_best_time = 1;
      show_coin_time = 1;
      show_par_time = 1;
      show_min_deaths = 1;
      show_max_kills = 1;
      show_times_played = 1;
      show_time_played = 1;
      show_worst_time = 1;
      show_average_time = 1;
      show_times_beat = 1;
      show_times_quit = 1;
      show_enemies_left = 1;
   }


   int lev = 0;
   int header = 0;
   int total = 0;


   // line type: header
   // -----------------------
   if (i == -1)
   {
      header = 1;
      lev = -1;
   }

   // line type: total
   // -----------------------
   if (i == 200)
   {
      total = 1;
      lev = -1;
   }

   // line type: level
   // -----------------------
   if ((i > -1) && (i < 200)) lev = i;


   int y_offset = 0;
   if (header) y_offset = 4;

   vline[vli++] = x; // first vline
   x += 8; // first text spacer

   int col = 0;
   int width = 0;
   int print_width = 0;


   if (show_level_name)
   {
      width = 16*8;
      print_width = 20;

      if (level_stats_show_level_number)
      {
         width += 4*8;
         print_width += 4;
      }



      if (draw)
      {
         if (header)
         {
            if (level_stats_print_to_console) printf("-------------------------------------------------------------\n");
            strcpy(msg, "Level");
         }

         else if (total) strcpy(msg, "Totals");
         else if (lev > 0)
         {
            if (level_stats_show_level_number) sprintf(msg, "%3d %s", lev, data[lev].level_name); // prepend level number
            else                               sprintf(msg, "%s",          data[lev].level_name); // just level name
         }
         al_draw_text( mFont.pr8, mColor.pc[15], x, y+y_offset,   0, msg);
         if (print_level_name) printf("%-*s", print_width, msg);
      }
      x += width + 8;
      vline[vli++] = x-4;
   }


   if (show_level_status)
   {
      width = 9*8;
      print_width = 9;

      if (draw)
      {
         col = 15;
         if (header) strcpy(msg, "Status");
         else if (total)
         {
            strcpy(msg, level_status_text[overworld_area_array[area].status]);
            col = level_status_color[overworld_area_array[area].status];
         }
         else
         {
            strcpy(msg, level_status_text[data[lev].status]);
            col = level_status_color[data[lev].status];
         }
         al_draw_text( mFont.pr8, mColor.pc[col], x+width/2, y+y_offset, ALLEGRO_ALIGN_CENTER, msg);
         if (print_level_status) printf("%-*s", print_width, msg);
      }
      x += width + 8;
      vline[vli++] = x-4;
   }



   if (show_purple_coins)
   {
      width = 7*8;
      print_width = 8;
      col = 15;

      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Purple");
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Coins");
            strcpy(msg, "Coins");
         }
         else
         {
            int tot_coins = data[lev].tot_coins;
            int max_coins = data[lev].max_coins_collected;
            if (total)
            {
               tot_coins = overworld_area_array[area].tot_coins;
               max_coins = overworld_area_array[area].max_coins_collected;
            }
            if (max_coins >= tot_coins) col = 8;
            sprintf(msg, "%d/%d", max_coins, tot_coins);
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y+y_offset*2, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_purple_coins) printf("%-*s", print_width, msg);
      }
      x += width + 8;
      vline[vli++] = x-4;
   }



   if (show_coin_time)
   {
      width = 10 * 8;
      print_width = 20;
      col = 15;
      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Best Time");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "All Coins");
            strcpy(msg, "Best Time All Coins");
         }
         else
         {
            if (total)
            {
               // in order for 'best time all coins' to have any meaning, all coins in the area must be collected
               if (overworld_area_array[area].status < 3) strcpy(msg, "n/a");
               else
               {
                  sprintf(msg, "%s", mMiscFnx.chrms(overworld_area_array[area].time_best_all_coins, msg));

                  // set color to purple if perfect
                  if (overworld_area_array[area].time_best_all_coins < overworld_area_array[area].time_par) col = 8;
               }

            }
            else
            {
               // if time == 0 or status indicates all coins have not been collected
               if ((data[lev].time_best_all_coins == 0) || (data[lev].status < 3)) strcpy(msg, "n/a");
               else
               {
                  if (data[lev].time_best_all_coins < data[lev].time_par) col = 8;
                  sprintf(msg, "%s", mMiscFnx.chrms(data[lev].time_best_all_coins, msg));
               }
            }
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_coin_time) printf("%-*s", print_width, msg);
      }
      x += width + 8;
      vline[vli++] = x-4;
   }


   if (show_best_time)
   {
      width = 10 * 8;
      print_width = 18;
      col = 15;

      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Best Time");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Overall");
            strcpy(msg, "Best Time Overall");
         }
         else
         {
            if (total)
            {
               // in order for 'best time overall' to have meaning, all levels in the area must be completed
               if (overworld_area_array[area].status < 2) strcpy(msg, "n/a");
               else sprintf(msg, "%s", mMiscFnx.chrms(overworld_area_array[area].time_best, msg));
            }
            else
            {
               // if time == 0 or status indicates all level have not been completed
               if ((data[lev].time_best == 0) || (data[lev].status < 2)) strcpy(msg, "n/a");
               else sprintf(msg, "%s", mMiscFnx.chrms(data[lev].time_best, msg));
            }
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_best_time) printf("%-*s", print_width, msg);
      }
      x += width + 8;
      vline[vli++] = x-4;
   }





   if (show_enemies_left)
   {
      width = 8 * 8;
      print_width = 13;
      col = 15;
      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Enemies");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Left");
            strcpy(msg, "Enemies Left");
         }
         else
         {
            if (total) sprintf(msg, "%d", overworld_area_array[area].min_enemies_left);
            else       sprintf(msg, "%d", data[lev].min_enemies_left);
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_enemies_left) printf("%-*s", print_width, msg);
      }
      x += width + 8;
      vline[vli++] = x-4;
   }


   if (show_par_time)
   {
      width = 7 * 8;
      print_width = 9;
      col = 15;
      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Par");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Time");
            strcpy(msg, "Par Time");
         }
         else
         {
            if (total) sprintf(msg, "%s", mMiscFnx.chrms(overworld_area_array[area].time_par, msg));
            else       sprintf(msg, "%s", mMiscFnx.chrms(data[lev].time_par, msg));
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_par_time) printf("%-*s", print_width, msg);
      }
      x += width + 8;
      vline[vli++] = x-4;
   }



   if (show_min_deaths)
   {
      width = 6 * 8;
      print_width = 11;
      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Min");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Deaths");
            strcpy(msg, "Min Deaths");
         }
         else
         {
            if (total) sprintf(msg, "%d", overworld_area_array[area].min_respawns);
            else       sprintf(msg, "%d", data[lev].min_respawns);
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_min_deaths) printf("%-*s", print_width, msg);
      }
      x += width + 8;
      vline[vli++] = x-4;
   }



   if (show_max_kills)
   {
      width = 7 * 8;
      print_width = 10;
      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Max");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Kills");
            strcpy(msg, "Max Kills");
         }
         else
         {
            if (total) sprintf(msg, "%d", overworld_area_array[area].max_enemies_killed);
            else       sprintf(msg, "%d", data[lev].max_enemies_killed);
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_max_kills) printf("%-*s", print_width, msg);
      }
      x += width+8;
      vline[vli++] = x-4;
   }










   if (show_times_played)
   {
      width = 5 * 8;
      print_width = 12;
      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Total");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Plays");
            strcpy(msg, "Total Plays");
         }
         else
         {
            if (total) sprintf(msg, "%d", overworld_area_array[area].times_played);
            else       sprintf(msg, "%d", data[lev].times_played);
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_times_played) printf("%-*s", print_width, msg);
      }
      x += width+8;
      vline[vli++] = x-4;
   }



   if (show_times_beat)
   {
      width = 5 * 8;
      print_width = 11;
      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Total");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Beat");
            strcpy(msg, "Total Beat");
         }
         else
         {
            if (total) sprintf(msg, "%d", overworld_area_array[area].times_beat);
            else       sprintf(msg, "%d", data[lev].times_beat);
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_times_beat) printf("%-*s", print_width, msg);
      }
      x += width+8;
      vline[vli++] = x-4;
   }

   if (show_times_quit)
   {
      width = 5 * 8;
      print_width = 11;
      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Total");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Quit");
            strcpy(msg, "Total Quit");
         }
         else
         {
            if (total) sprintf(msg, "%d", overworld_area_array[area].times_quit);
            else       sprintf(msg, "%d", data[lev].times_quit);
            al_draw_text(mFont.pr8, mColor.pc[col], x+width/2, y, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_times_quit) printf("%-*s", print_width, msg);
      }
      x += width+8;
      vline[vli++] = x-4;
   }

   if (show_time_played)
   {
      width = 9 * 8;
      print_width = 11;
      col = 15;

      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Total");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Time");
            strcpy(msg, "Total Time");
         }
         else
         {
            if (total) sprintf(msg, "%s", mMiscFnx.chrms(overworld_area_array[area].time_total, msg));
            else sprintf(msg, "%s", mMiscFnx.chrms(data[lev].time_total, msg));
            al_draw_text( mFont.pr8, mColor.pc[col], x+width/2, y+y_offset, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_time_played) printf("%-*s", print_width, msg);

         // print total frames for testing
         if (total && print_time_played_frames) printf("Total Time:%d", overworld_area_array[area].time_total);

      }

      x += width+8;
      vline[vli++] = x-4;
   }


   if (show_worst_time)
   {
      width = 6 * 8;
      print_width = 11;
      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Worst");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Time");
            strcpy(msg, "Worst Time");
         }
         else
         {
            if (total) strcpy(msg, "n/a");
            else sprintf(msg, "%s", mMiscFnx.chrms(data[lev].time_worst, msg));
            al_draw_text( mFont.pr8, mColor.pc[col], x+width/2, y+y_offset, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_worst_time) printf("%-*s", print_width, msg);
      }
      x += width+8;
      vline[vli++] = x-4;
   }

   if (show_average_time)
   {
      width = 7 * 8;
      print_width = 13;
      if (draw)
      {
         if (header)
         {
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y,   ALLEGRO_ALIGN_CENTER, "Average");
            al_draw_text(mFont.pr8, mColor.pc[15], x+width/2, y+8, ALLEGRO_ALIGN_CENTER, "Time");
            strcpy(msg, "Average Time");
         }
         else
         {
            if (total) strcpy(msg, "n/a");
            else sprintf(msg, "%s", mMiscFnx.chrms(data[lev].time_average, msg));
            al_draw_text( mFont.pr8, mColor.pc[col], x+width/2, y+y_offset, ALLEGRO_ALIGN_CENTER, msg);
         }
         if (print_average_time) printf("%-*s", print_width, msg);
      }
      x += width+8;
      vline[vli++] = x-4;
   }
   if (draw && level_stats_print_to_console) printf("\n");


   if (x > max_x) max_x = x; // max line length

   y+=8; // next line
   if (i == -1) y+=8; // extra line for column header
}

void mwLevel::show_level_stats_title_and_header(int x1, int x2, int& gy, int& ty, int& max_x, int& y, int draw, int area, int col, const char* title)
{
   int ys = 16;
   ty = y + (ys-8) / 2; // save text y pos so we can add more text here later

   if (draw)
   {
      al_draw_rectangle(x1, y, x2, y+ys, mColor.pc[col], 1);            // frame
      al_draw_text(mFont.pr8, mColor.pc[15], x1+8, ty, 0, title);

      al_draw_line(x1+172, y, x1+172, y+ys, mColor.pc[col], 1);         // vlines for complete and perfect
      al_draw_line(x1+316, y, x1+316, y+ys, mColor.pc[col], 1);
   }

   gy = y += ys;

   // column header
   if (draw) al_draw_line(x1, y, x2, y, mColor.pc[col], 1);
   y+=2;
   show_level_stats_row(area, -1, x1, x2, draw, max_x, y);
   y+=2;
}


void mwLevel::show_level_stats_totals(int x1, int x2, int gy, int ty, int& max_x, int& y, int draw, int area, int col)
{
   show_level_stats_row(area, 200, x1, x2, draw, max_x, y);
   y+=4;
   if (draw) al_draw_line(x1, y, x2, y, mColor.pc[col], 1);

   if (draw)
   {
      float lc = 100*(float)overworld_area_array[area].num_levels_complete / (float)overworld_area_array[area].num_levels_total;
      float lp = 100*(float)overworld_area_array[area].num_levels_perfect / (float)overworld_area_array[area].num_levels_total;
      al_draw_textf(mFont.pr8, mColor.pc[15], x1+180, ty,   0, "Complete:%2.1f%%", lc);
      al_draw_textf(mFont.pr8, mColor.pc[15], x1+324, ty,   0, "Perfect:%2.1f%%", lp);
   }

   // draw vlines
   if (draw)
      for (int i=0; i<20; i++)
         if (vline[i]) al_draw_line(vline[i], gy, vline[i], y, mColor.pc[col], 1);

   y+=8;
}

void mwLevel::show_level_stats_outline_with_thicker_lines(int x1, int x2, int gy, int y, int c)
{
   al_draw_rounded_rectangle(x1, gy-16, x2, y-8, 1, 1, mColor.pc[c], 3);
   al_draw_line(x1, gy, x2, gy, mColor.pc[c], 2);
   al_draw_line(x1, gy+20, x2, gy+20, mColor.pc[c], 2);
   al_draw_line(x1, y-24, x2, y-24, mColor.pc[c], 2);
}


void mwLevel::show_level_stats_grand_total(int x1, int x2, int &y, int draw, int bco, int &gy, int &ty, int &max_x)
{
   int ac = 3; // area color
   if (draw) al_draw_filled_rectangle(x1, y, x2, y+50, mColor.pc[ac+bco]); // background color
   show_level_stats_title_and_header(x1, x2, gy, ty, max_x, y, draw, 0, ac, "Grand Totals");
   if (draw) al_draw_line(x1, y, x2, y, mColor.pc[ac], 1);
   y +=4;
   show_level_stats_totals(x1, x2, gy, ty, max_x, y, draw, 0, ac);
   if (draw) show_level_stats_outline_with_thicker_lines(x1, x2, gy, y, ac);
}



void mwLevel::show_level_stats_main_area(int x1, int x2, int &y, int draw, int bco, int &gy, int &ty, int &max_x)
{
   // base y size
   int y_size = 52;

   // for every visible area, add 8 for every level in the area and add 4 for padding
   for (int area=2; area<7; area++)
      if (overworld_area_array[area].visible)
      {
         for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
            if (data[i].area == area) y_size+=8;
         y_size+=4;
      }

   // area color
   int ac = 4;

   // fill with background color
   if (draw) al_draw_filled_rectangle(x1, y, x2, y+y_size, mColor.pc[ac+bco]); // background

   // use 10 as an area sub-total for all main game areas
   clear_tally_area(10);

   // draw title and column header
   show_level_stats_title_and_header(x1, x2, gy, ty, max_x, y, draw, 10, ac, "Main Game");

   // line before levels
   if (draw) al_draw_line(x1, y, x2, y, mColor.pc[ac], 1);
   y+=4;

   // draw rows
   for (int area=2; area<7; area++)
      if (overworld_area_array[area].visible)
      {
         for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
            if (area_array[i][1] == area)
            {
               int lev = area_array[i][0];
               tally_level(10, lev);
               show_level_stats_row(area, lev, x1, x2, draw, max_x, y);
            }
         // draw line separating areas
         if (draw) al_draw_line(x1, y+2, x2, y+2, mColor.pc[ac], 1);
         y+=4;
      }

   y+=2;

   // draw totals
   show_level_stats_totals(x1, x2, gy, ty, max_x, y, draw, 10, ac);

   // add sub-total to grand totals
   add_tally_area(0, 10);

   // draw thicker outline
   if (draw) show_level_stats_outline_with_thicker_lines(x1, x2, gy, y, ac);

   // adjust y for next section
   y-=5;
}

void mwLevel::show_level_stats_area(int area, int x1, int x2, int &y, int draw, int bco, int &gy, int &ty, int &max_x)
{
   // base y size
   int y_size = 58;

   // add 8 for every level
   for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
      if (data[i].area == area) y_size+=8;

   // area color
   int ac = overworld_area_array[area].color;

   // fill with background color
   if (draw) al_draw_filled_rectangle(x1, y, x2, y+y_size, mColor.pc[ac+bco]);

   // draw title and column header
   show_level_stats_title_and_header(x1, x2, gy, ty, max_x, y, draw, area, ac, overworld_area_array[area].name);

   // line before levels
   if (draw) al_draw_line(x1, y, x2, y, mColor.pc[ac], 1);
   y+=4;

   tally_area(area);

   // draw rows
   for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
      if (area_array[i][1] == area)
         show_level_stats_row(area, area_array[i][0], x1, x2, draw, max_x, y);

   // line after levels
   if (draw) al_draw_line(x1, y+4, x2, y+4, mColor.pc[ac], 1);
   y+=8;

   // draw totals
   show_level_stats_totals(x1, x2, gy, ty, max_x, y, draw, area, ac);

   // draw thicker outline
   if (draw) show_level_stats_outline_with_thicker_lines(x1, x2, gy, y, ac);

   // adjust y for next section
   y-=5;
}


void mwLevel::show_level_stats_all_levels(int x1, int x2, int &y, int draw, int bco, int &gy, int &ty, int &max_x, int order)
{
   // base y size
   int y_size = 58;

   // add 8 for every level
   for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
      if (data[i].area) y_size+=8;

   // area color
   int ac = 1;

   // fill with background color
   if (draw) al_draw_filled_rectangle(x1, y, x2, y+y_size, mColor.pc[ac+bco]);

   clear_tally_area(10);

   // draw title and column header
   show_level_stats_title_and_header(x1, x2, gy, ty, max_x, y, draw, 10, ac, "All Levels");

   // line before levels
   if (draw) al_draw_line(x1, y, x2, y, mColor.pc[ac], 1);
   y+=4;

   if (order)
   {
      //iterate levels in numerical order and draw rows
      for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
         if (data[i].area)
         {
            int lev = i;
            tally_level(10, lev);
            show_level_stats_row(10, lev, x1, x2, draw, max_x, y);
         }

   }
   else
   {
      // iterate levels in area order and draw rows
      for (int i=0; i<PM_MAX_LEVEL_NUM; i++)
         if (area_array[i][1])
         {
            int lev = area_array[i][0];
            tally_level(10, lev);
            show_level_stats_row(10, lev, x1, x2, draw, max_x, y);
         }
   }




   // line after levels
   if (draw) al_draw_line(x1, y+4, x2, y+4, mColor.pc[ac], 1);
   y+=8;

   // draw totals
   show_level_stats_totals(x1, x2, gy, ty, max_x, y, draw, 10, ac);

   // draw thicker outline
   if (draw) show_level_stats_outline_with_thicker_lines(x1, x2, gy, y, ac);
}


void mwLevel::show_level_stats(int xc, int y1, int msg_type)
{
    //printf("show_level_stats\n");
   //double t = al_get_time();
   if (level_stats_bmp_msg_type != msg_type)
   {
      // run draw to get w and h
      draw_level_stats(level_stats_bmp_w, level_stats_bmp_h, 0, msg_type);

      // recreate bitmap
      al_destroy_bitmap(level_stats_bitmap);
      level_stats_bitmap = al_create_bitmap(level_stats_bmp_w, level_stats_bmp_h);
      al_set_target_bitmap(level_stats_bitmap);
      al_clear_to_color(mColor.pc[0]);

      // draw
      draw_level_stats(level_stats_bmp_w, level_stats_bmp_h, 1, msg_type);

      level_stats_bmp_msg_type = msg_type;
   }

   if (level_stats_bmp_msg_type == msg_type)
   {
      if (msg_type == 1) al_set_target_backbuffer(mDisplay.display);
      if (msg_type == 2) al_set_target_backbuffer(mDisplay.display);
      if (msg_type == 3) al_set_target_backbuffer(mDisplay.display);
      if (msg_type >  9) al_set_target_bitmap(level_buffer);
      al_draw_bitmap(level_stats_bitmap, xc-level_stats_bmp_w/2, y1, 0);
   }
   //printf("%d - time to show level stats: %f us\n", mLoop.frame_num, (al_get_time() - t)*1000000);
}


void mwLevel::draw_level_stats(int &w, int &h, int draw, int msg_type)
{
   //printf("draw_level_stats draw:%d  type:%d\n", draw, msg_type);

   int x1 = 2;   // these are based on a frame width of 2
   int x2 = w-2;
   int y = 2;

   int ty = 0; // frame and title set ty, then later totals draw text there
   int gy = y; // keeps track of the top of section for drawing frames later

   int max_x = 0;

   // reset vlines
   vli = 0;
   //for (int i=0; i<20; i++) vline[i] = 0;

   int bco = 224;  // -16; // + 16 * mLoop.pct_y; // background color offset


   // all (called from settings)
   if (msg_type == 2)
   {
      row_type = 1;
      show_level_stats_all_levels(x1, x2, y, draw, bco, gy, ty, max_x, 0);
   }

   // all (called from settings)
   if (msg_type == 3)
   {
      row_type = 1;
      show_level_stats_all_levels(x1, x2, y, draw, bco, gy, ty, max_x, 1);
   }


   // all (called from settings)
   if (msg_type == 1)
   {
      row_type = 1;

      // clear grand totals
      clear_tally_area(0);

      // by default start with perfect status and go down from there to the lowest status of any area
      overworld_area_array[0].status = 4;

      // always show training
      if (overworld_area_array[1].visible) show_level_stats_area(1, x1, x2, y, draw, bco, gy, ty, max_x);
      add_tally_area(0, 1);

      // only show main if any area in main is visible
      int show_main = 0;
      for (int area=2; area<7; area++)
         if (overworld_area_array[area].visible) show_main = 1;
      if (show_main) show_level_stats_main_area(x1, x2, y, draw, bco, gy, ty, max_x);


      if (overworld_area_array[7].visible)
      {
         show_level_stats_area(7, x1, x2, y, draw, bco, gy, ty, max_x); // extra
         add_tally_area(0, 7);
      }

      if (overworld_area_array[8].visible)
      {
         show_level_stats_area(8, x1, x2, y, draw, bco, gy, ty, max_x); // demo
         add_tally_area(0, 8);
      }

      show_level_stats_grand_total(x1, x2, y, draw, bco, gy, ty, max_x); // grand totals


      // clear_tally_area(0);
      //
      // for (int area=1; area<7; area++)
      //    if (overworld_area_array[area].visible)
      //    {
      //       show_level_stats_area(area, x1, x2, y, draw, bco, gy, ty, max_x);
      //       add_tally_area(0, area);
      //    }
      // show_level_stats_grand_total(x1, x2, y, draw, bco, gy, ty, max_x); // grand totals


      // show_level_stats_area(1, x1, x2, y, draw, bco, gy, ty, max_x); // training
      // show_level_stats_main_area(x1, x2, y, draw, bco, gy, ty, max_x); // main
      // show_level_stats_area(7, x1, x2, y, draw, bco, gy, ty, max_x); // extra
      // show_level_stats_area(8, x1, x2, y, draw, bco, gy, ty, max_x); // demo
      // show_level_stats_grand_total(x1, x2, y, draw, bco, gy, ty, max_x); // grand totals

   }

   // overworld all areas
   if (msg_type == 10)
   {
      row_type = 0;

      // clear grand totals
      clear_tally_area(0);

      // by default start with perfect status and go down from there to the lowest status of any area
      overworld_area_array[0].status = 4;

      row_type = 0;
      for (int area=1; area<7; area++)
         if (overworld_area_array[area].visible)
         {
            show_level_stats_area(area, x1, x2, y, draw, bco, gy, ty, max_x);
            add_tally_area(0, area);
         }
      show_level_stats_grand_total(x1, x2, y, draw, bco, gy, ty, max_x); // grand totals
   }

   // overworld single area
   if (msg_type > 20) // show single area
   {
      row_type = 0;
      int area = msg_type - 20;
      show_level_stats_area(area, x1, x2, y, draw, bco, gy, ty, max_x);
      y+=5; // add space between sections
   }

   y-=8;

   // set actual w and h
   w = max_x - x1;
   h = y+1;
}
