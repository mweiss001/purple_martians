// mwLoopRemoteControl.cpp

#include "pm.h"
#include "mwLoop.h"
#include "mwNetgame.h"
#include "mwPacketBuffer.h"
#include "mwVisualLevel.h"
#include "mwInput.h"
#include "mwMiscFnx.h"
#include "mwLevel.h"
#include "mwDisplay.h"
#include "mwScreen.h"
#include "mwColor.h"
#include "mwFont.h"
#include "mwGameState.h"
#include "mwWidget.h"
#include "mwQuickGraph2.h"




void mwLoop::column_header_button(int i, int &x, int y, const char * name, bool &changed)
{
   if (mWidget.mButton(3,x,0,   1, y+1, 9,   1, 0, 3, 1,    0, -1, mQuickGraph2[i].col1 + (!mQuickGraph2[i].active)*128,  15, 0, name, 0))
   {
      mQuickGraph2[i].active = !mQuickGraph2[i].active;
      changed = 1;
   }
   x+=48;
}



void mwLoop::remote_control_loop()
{

   double t0 = al_get_time();

   mPacketBuffer.rx_and_proc();


   int fn = mLevel.mPlayer.loc[0].srv_frame_num; // set frame number from last snfo packet update

   // check how long since last rtcl packet has been sent, and send keep alive packet if too long
   if (++remote_frames_since_last_rctl_sent > 100) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_keep_alive, 0);

   // check how long since last snfo packet received
   if (++frame_num > fn + 40) mScreen.rtextout_centre(mFont.bltn, NULL, mDisplay.SCREEN_W/2, mDisplay.SCREEN_H/2, 10, -2, 1, "LOST SERVER CONNECTION!");



   char msg[200];
   int cx = 10, cy = 10;

   bool resize_graphs = 0;


   al_set_target_backbuffer(mDisplay.display);
   al_flip_display();
   al_clear_to_color(al_map_rgb(0,0,0));

   if (mInput.key[ALLEGRO_KEY_ESCAPE][0]) state[0] = PM_PROGRAM_STATE_QUIT;



   al_draw_textf(mFont.pr8, mColor.pc[13], cx,     cy, 0, "Server Remote Control ");
   al_draw_textf(mFont.pr8, mColor.pc[15], cx+180, cy, 0, "Version:%s  Uptime:%s", mLevel.mPlayer.loc[0].srv_version, mMiscFnx.chrmhd(mLevel.mPlayer.loc[0].srv_uptime, msg));
   al_draw_textf(mFont.pr8, mColor.pc[15], cx,  cy+10, 0, "Level:[%d] - Time:[%s] - Moves:[%d] - Enemies:[%d]", mLevel.mPlayer.loc[0].srv_level, mMiscFnx.chrms(fn, msg), mLevel.mPlayer.loc[0].srv_total_game_moves, mLevel.mPlayer.loc[0].srv_num_enemy);
   cy+=20;


   // draw server debug grid
   mScreen.sdg_show(cx, cy);


   // add buttons that overlay the column headers in server debug grid (these are used to toggle the graph for the column)
   cx = 38;
   column_header_button(0, cx, cy, "cpu",  resize_graphs);
   column_header_button(1, cx, cy, "sync", resize_graphs);
   column_header_button(2, cx, cy, "ping", resize_graphs);
   column_header_button(3, cx, cy, "difs", resize_graphs);
   column_header_button(4, cx, cy, "tkbs", resize_graphs);
   column_header_button(5, cx, cy, "rwnd", resize_graphs);
   column_header_button(6, cx, cy, "lcor", resize_graphs);
   cx+=96;
   column_header_button(7, cx, cy, "rcor", resize_graphs);

   cy+=78;


   // -------------------------------------------
   // first column of controls
   // -------------------------------------------
   cx = 10;
   int rcy = cy; // remember cy

   int cs = 16; // control spacing
   int btw = 12, bth = 12; // button size
   int btc = 15+96; // button color

   int b1x = cx+2;
   int tx  = cx+32;
   int b2x = cx+52;


   int gfc = 10; // group frame color
   if (mWidget.mCheckBox(0, cx, cx+200, cy, 16,  gfc, mGameState.server_force_client_offset, "Force Client Offset", 15, 15, 0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_force_client_offset, 0);

   if (mWidget.mButtonNB(0, b1x, b1x+btw,   1, cy, bth-2,    1, 2, 0, 1,   btc, 0, 15, 0, 0, "-",   0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_client_offset_adj, -0.005);

   al_draw_textf(mFont.pr8, mColor.pc[15], tx, cy+1, ALLEGRO_ALIGN_CENTER, "%2.0f", mGameState.client_chase_offset*1000);
   if (mWidget.mButtonNB(0, b2x, b2x+btw,   1, cy, bth-2,    1, 2, 0, 1,   btc, 0, 15, 0, 0, "+",   0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_client_offset_adj, +0.005);


   al_draw_text(mFont.pr8, mColor.pc[15], cx+76, cy+1, 0, "Offset (ms)");
   al_draw_rectangle(b1x-2, cy-2, b1x+198, cy+cs-4, mColor.pc[gfc], 1);

   cy+=20;

   gfc = 9; // group frame color
   if (mWidget.mCheckBox(0, cx, cx+200, cy, 16,  gfc, mGameState.player_vs_player_shots, "Player vs Player Shots", 15, 15, 0) ) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_pvp_shots_toggle, 0);
   cy-=2;
   if (mWidget.mCheckBox(0, cx, cx+200, cy, 16,  gfc, mGameState.player_vs_self_shots,   "Player vs Self Shots",   15, 15, 0) ) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_pvs_shots_toggle, 0);


   int inc = 1;
   if (mInput.CTRL()) inc = 10;


   if (mWidget.mButtonNB(0, b1x, b1x+btw,   1, cy, bth-2,    1, 2, 0, 1,   btc, 0, 15, 0, 0, "-",   0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_pvp_shot_damage_adj, -inc);
   al_draw_textf(mFont.pr8, mColor.pc[15], tx, cy+1, ALLEGRO_ALIGN_CENTER, "%d", mGameState.player_vs_player_shot_damage);
   if (mWidget.mButtonNB(0, b2x, b2x+btw,   1, cy, bth-2,    1, 2, 0, 1,   btc, 0, 15, 0, 0, "+",   0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_pvp_shot_damage_adj, +inc);


   al_draw_text(mFont.pr8, mColor.pc[15], cx+76, cy+1, 0, "Shot Damage");
   al_draw_rectangle(b1x-2, cy-2, b1x+198, cy+cs-4, mColor.pc[gfc], 1);


   int max_cy = cy+16; // max cy, for marking where to start next section


   // -------------------------------------------
   // second column of controls
   // -------------------------------------------
   cx = 240;
   cy = rcy+2; // restore cy

   b1x = cx + 2;
   tx  = cx +32;
   b2x = cx +52;

   gfc = 8; // group frame color
   if (mWidget.mButtonNB(0, b1x, b1x+btw,   1, cy, bth-2,    1, 2, 0, 1,   btc, 0, 15, 0, 0, "-",   0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_zlib_compression_adj, -1);

   al_draw_textf(mFont.pr8, mColor.pc[15], tx, cy+1, ALLEGRO_ALIGN_CENTER, "%d", mLevel.mPlayer.loc[0].srv_zlib_cmp);
   if (mWidget.mButtonNB(0, b2x, b2x+btw,   1, cy, bth-2,    1, 2, 0, 1,   btc, 0, 15, 0, 0, "+",   0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_zlib_compression_adj, 1);


   al_draw_text(mFont.pr8, mColor.pc[15], cx+76, cy+1, 0, "zlib compression level");
   al_draw_rectangle(b1x-2, cy-2, b1x+270, cy+cs-4, mColor.pc[gfc], 1);

   cy+=20;



   gfc = 14; // group frame color
   if (mWidget.mButtonNB(0, b1x, b1x+btw,   1, cy, bth-2,    1, 2, 0, 1,   btc, 0, 15, 0, 0, "-",   0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_extra_packet_num_adj, -1);

   al_draw_textf(mFont.pr8, mColor.pc[15], tx, cy+1, ALLEGRO_ALIGN_CENTER, "%d", mLevel.mPlayer.loc[0].srv_extra_packets_num);
   if (mWidget.mButtonNB(0, b2x, b2x+btw,   1, cy, bth-2,    1, 2, 0, 1,   btc, 0, 15, 0, 0, "+",   0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_extra_packet_num_adj, 1);

   al_draw_text(mFont.pr8, mColor.pc[15], cx+76, cy+1, 0, "number of extra packets");
   al_draw_rectangle(b1x-2, cy-2, b1x+270, cy+cs-4, mColor.pc[gfc], 1);



   cy+=cs-2;
   if (mWidget.mButtonNB(0, b1x, b1x+btw,   1, cy, bth-2,    1, 2, 0, 1,   btc, 0, 15, 0, 0, "-",   0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_extra_packet_siz_adj, -100);
   al_draw_textf(mFont.pr8, mColor.pc[15], tx, cy+1, ALLEGRO_ALIGN_CENTER, "%d", mLevel.mPlayer.loc[0].srv_extra_packets_size);
   if (mWidget.mButtonNB(0, b2x, b2x+btw,   1, cy, bth-2,    1, 2, 0, 1,   btc, 0, 15, 0, 0, "+",   0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_extra_packet_siz_adj, 100);
   al_draw_text(mFont.pr8, mColor.pc[15], cx+76, cy+1, 0, "extra packet size");
   al_draw_rectangle(b1x-2, cy-2, b1x+270, cy+cs-4, mColor.pc[gfc], 1);

   cy+=20;

   gfc = 7; // group frame color
   if (mWidget.mCheckBox(0, cx, cx+200, cy, 16,  gfc, mGameState.server_force_fakekey, "Server Force Fakekey", 15, 15, 0) ) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_fakekey_toggle, 0);

   cy+=20;


   // -------------------------------------------
   // third column of controls
   // -------------------------------------------
   cx = 540;
   cy = rcy; // restore cy
   int cxc2 = cx + 100;


   if (mWidget.mButton(5, cxc2, 0, cy, 16,   1, 2, 0, 1,    13, 13, 15, 0, 0, " Select and Reload Level ", 0))
   {
      if (mVisualLevel.visual_level_select(150) == 1) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_server_reload, mLevel.start_level);
   }
   cy+=6;
   if (mWidget.mButton(5, cxc2, 0, cy, 16,   1, 2, 0, 1,    9, 9, 15, 0, 0, " Reload Current Level ", 0)) mNetgame.client_send_rctl_packet(PM_RCTL_PACKET_TYPE_server_reload, -1);
   cy+=10;
   static int show_bandwidth = 0;


   if (mWidget.mButton(3, cx, 0,   1, cy, 12,   0, 0, 3, 1,    0, 15, 15,  14, 0, "Show/Hide Bandwidth", 0)) show_bandwidth = !show_bandwidth;


   // position of next section under buttons
   cx = 10;
   cy = max_cy;


   if (show_bandwidth) mScreen.draw_bandwidth_stats(cx, cy); // bandwidth stats


   // now I know how much space I have left for graphs
   int height = mDisplay.SCREEN_H - cy - 20;
   int width = mDisplay.SCREEN_W - 20;

   // has height or width changed?
   if ((remote_graphs_height != height) || (remote_graphs_width != width))
   {
      remote_graphs_height = height;
      remote_graphs_width = width;
      resize_graphs = 1;
   }

   if (resize_graphs)
   {
      // each graph has a suggested height, this will only be used to scale them relative to each other
      mQuickGraph2[0].set_size(remote_graphs_width, 100,  0);
      mQuickGraph2[1].set_size(remote_graphs_width, 100, 0);
      mQuickGraph2[2].set_size(remote_graphs_width, 100, 0);
      mQuickGraph2[3].set_size(remote_graphs_width, 40,  0);
      mQuickGraph2[4].set_size(remote_graphs_width, 40,  0);
      mQuickGraph2[5].set_size(remote_graphs_width, 40,  0);
      mQuickGraph2[6].set_size(remote_graphs_width, 100, 0);
      mQuickGraph2[7].set_size(remote_graphs_width, 100, 0);

      // iterate all and tally graph height and space between them
      float gs=0; // graph space
      int gc=0; // graph count

      for (int i=0; i<8; i++)
         if (mQuickGraph2[i].active)
         {
            gs+=mQuickGraph2[i].height;
            gc++;
         }

      int bs = (gc-1) * 10; // buffer space
      float ts = remote_graphs_height - bs; // space available

      if ((gs != 0) && (ts > 0))
      {
         float ra = (float)ts / (float)gs;   // ratio of space available to requested
         // scale all the heights
         for (int i=0; i<8; i++)
            if (mQuickGraph2[i].active) mQuickGraph2[i].set_size(remote_graphs_width, mQuickGraph2[i].height * ra, 1);
      }

      // set positions
      int gx = 4;
      int gy = mDisplay.SCREEN_H;

      for (int i=0; i<8; i++)
         if (mQuickGraph2[i].active)
         {
            gy-= mQuickGraph2[i].height + 10;
            mQuickGraph2[i].set_pos(gx, gy);
         }

      al_set_target_backbuffer(mDisplay.display);
   }

   // draw graphs
   for (int i=0; i<8; i++)
      if (mQuickGraph2[i].active) mQuickGraph2[i].draw_graph();


   // --------------------------------------------
   // measure time it took to process loop
   // --------------------------------------------
   double pt = al_get_time() - t0;

   // convert to 'cpu', a percent of the total frame time (25ms)
   float cpu = (pt / 0.025) * 100;

   // store in local cpu variables
   add_local_cpu_data(cpu);

   // draw local cpu graph in top right corner
   mQuickGraph2[9].set_size(160, 20, 0);
   mQuickGraph2[9].set_pos(mDisplay.SCREEN_W-mQuickGraph2[9].width-28, 4);
   mQuickGraph2[9].draw_graph();

}


