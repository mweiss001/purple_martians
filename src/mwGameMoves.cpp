// mwGameMoves.cpp

#include "pm.h"
#include "mwGameMoves.h"
#include "mwNetgame.h"
#include "mwLog.h"
#include "mwLoop.h"
#include "mwLevel.h"
#include "mwGameEvent.h"
#include "mwInput.h"
#include "mwDisplay.h"
#include "mwDemoMode.h"
#include "mwDemoRecord.h"
#include "mwGameState.h"
#include "mwGmInfo.h"
#include "mwScreen.h"
#include "mwMain.h"
#include "mwMiscFnx.h"

#include "mwSql.h"


mwGameMoves mGameMoves;

mwGameMoves::mwGameMoves()
{
   sprintf(last_loaded_gm_filename, "%s", "");
   sprintf(last_loaded_gm_path, "%s", "");

   initialize();
}


void mwGameMoves::initialize()
{
   memset(arr, 0, sizeof arr);
   //for (int x=0; x<GAME_MOVES_SIZE; x++) clear_single(x);
   entry_pos = 0;
   current_pos = 0;

   HEADER_version = 0;
   HEADER_muid.clear();
   HEADER_create_timestamp.clear();
   HEADER_modify_timestamp.clear();
   HEADER_level = 0;
   HEADER_last_frame = 0;
   HEADER_num_entries = 0;

   status = 0;
}





void mwGameMoves::new_level()
{
   initialize();
   HEADER_create_timestamp = mMiscFnx.timestamp_UTC_ISO8601();
   HEADER_muid = mMiscFnx.generate_muid();
   HEADER_level = mLevel.play_level;
   status = 1;
   if (mNetgame.ima_server) create_gm_session_links();
}


void mwGameMoves::clear_single(int i)
{
   for (int y=0; y<4; y++) arr[i][y] = 0;
}

// removes entry i and slides all the rest down
void mwGameMoves::gm_remove(int i)
{
   if (entry_pos > 1)
   {
      for (int x=i; x<entry_pos-1; x++)
         for (int k=0; k<4; k++) arr[x][k] = arr[x+1][k];
      entry_pos--;
   }
}

void mwGameMoves::gm_swap(int i, int j)
{
   for (int k=0; k<4; k++)
   {
      int tmp = arr[i][k];
      arr[i][k] = arr[j][k];
      arr[j][k] = tmp;
   }
}

void mwGameMoves::gm_sort()
{
/*


   void mwGameMoves::gm_sort()
   {
      // first sort by frame
      int swap_flag = 1;
      while (swap_flag)
      {
         swap_flag = 0;
         for (int x=0; x<entry_pos-1; x++)
         {
            if (arr[x][0] > arr[x+1][0])
            {
               gm_swap(x, x+1);
               swap_flag++; // if any swaps
            }
         }
      }

      // then sort by type
      swap_flag = 1;
      while (swap_flag)
      {
         swap_flag = 0;
         for (int x=0; x<entry_pos-1; x++)
         {
            if (arr[x][0] == arr[x+1][0]) // same frame num
            {
               int t1 = mGameMoves.arr[x][1];
               if (t1 & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) t1 = 1;

               int t2 = mGameMoves.arr[x+1][1];
               if (t2 & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) t2 = 1;

               if (t1 > t2) // sort by player num
               {
                  gm_swap(x, x+1);
                  swap_flag++; // if any swaps
               }
            }
         }
      }

      // then sort by player num
      swap_flag = 1;
      while (swap_flag)
      {
         swap_flag = 0;
         for (int x=0; x<entry_pos-1; x++)
         {
            int t1 = mGameMoves.arr[x][1];
            if (t1 & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) t1 = 1;

            int t2 = mGameMoves.arr[x+1][1];
            if (t2 & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) t2 = 1;

            if (t1 == t2) // same type
            {
               int p1 = get_player_num_from_game_move(x);
               int p2 = get_player_num_from_game_move(x+1);

               if (p1 > p2) // sort by player num
               {
                  gm_swap(x, x+1);
                  swap_flag++; // if any swaps
               }
            }
         }
      }












  */























   int swap_flag = 1;
   while (swap_flag)
   {
      swap_flag = 0;
      for (int x=0; x<entry_pos-1; x++)
      {

         // first sort by frame
         int f1 = arr[x][0];
         int f2 = arr[x+1][0];

         if (f1 == f2) // same frame num
         {
            // sort by type
            int t1 = mGameMoves.arr[x][1];
            if (t1 & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) t1 = 1;

            int t2 = mGameMoves.arr[x+1][1];
            if (t2 & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) t2 = 1;

            if (t1 == t2) // same type
            {
               // sort by player num
               int p1 = get_player_num_from_game_move(x);
               int p2 = get_player_num_from_game_move(x+1);
               if (p1 > p2) // swap player num
               {
                  gm_swap(x, x+1);
                  swap_flag++; // if any swaps
               }
            }
            if (t1 > t2) // swap type
            {
               gm_swap(x, x+1);
               swap_flag++; // if any swaps
            }
         }
         if (f1 > f2) // swap frame
         {
            gm_swap(x, x+1);
            swap_flag++; // if any swaps
         }
      }
   }



   // then put shot config first of all in the same frame
   swap_flag = 1;
   while (swap_flag)
   {
      swap_flag = 0;
      for (int x=0; x<entry_pos-1; x++)
      {
         if (arr[x][0] == arr[x+1][0]) // same frame num
            if (arr[x][1] != PM_GAMEMOVE_TYPE_SHOT_CONFIG &&  arr[x+1][1] == PM_GAMEMOVE_TYPE_SHOT_CONFIG)
            {
               gm_swap(x, x+1);
               swap_flag++; // if any swaps
            }
      }
   }

   // now remove all zero entries from the start
   for (int x=0; x<entry_pos; x++)
      if ((entry_pos > 1) && (arr[x][0] == 0) && (arr[x][1] == 0) && (arr[x][2] == 0) && (arr[x][3] == 0) )
      {
         gm_remove(x);
         x--;
      }
}

void mwGameMoves::remove_doubled_moves()
{
   gm_sort();
   for (int p=0; p<NUM_PLAYERS; p++)
   {
      int cm = 0; // initial move
      for (int x=0; x<entry_pos; x++)
      {
         if ((arr[x][2] == p) && (arr[x][1] == PM_GAMEMOVE_TYPE_PLAYER_MOVE))
         {
            if (arr[x][3] != cm) cm = arr[x][3]; // different cm, update
            else clear_single(x);  // same cm, clear
         }
      }
   }
   gm_sort();
}



int mwGameMoves::has_player_acknowledged(int p)
{
   if (mLevel.mPlayer.syn[p].paused_type == PM_PLAYER_PAUSED_TYPE_HEADLESS_SERVER) return 1; // headless server player
   int start_pos = entry_pos;
   int end_pos = start_pos - 1000;
   if (end_pos < 0) end_pos = 0;
   for (int x=start_pos; x>end_pos; x--) // look back for ack
      if ((arr[x][1] == PM_GAMEMOVE_TYPE_LEVEL_DONE_ACK) && (arr[x][2] == p) && (arr[x][0] <= mLoop.frame_num)) return 1;
   return 0;
}


// processes all entries in the game_moves array that match current frame_num
void mwGameMoves::proc()
{
   // search entire range
   int start_index = entry_pos-1;
   int end_index = 0;

   if (!(mLoop.state[1] == PM_PROGRAM_STATE_DEMO_RECORD))
   {
      // reduce search range
      start_index = current_pos + 100;
      if (start_index > entry_pos-1) start_index = entry_pos-1;

      end_index = current_pos - 100;
      if (end_index < 0) end_index = 0;
   }

   for (int x=start_index; x>=end_index; x--)  // search backwards from start_index to end_index
   {
      if (arr[x][0] == mLoop.frame_num) // found frame number that matches current frame
      {
         if (!(mLoop.state[1] == PM_PROGRAM_STATE_DEMO_RECORD))
            if (x > current_pos) current_pos = x; // index of last used gm - keep this at the most recent one, never go back

         int t = arr[x][1];
         if (t & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) // new version with embedded name
         {
            // decode and call original function
            int p, c;
            char name[9] = { 0 };
            mMiscFnx.gma_to_val(arr[x][1], arr[x][2], arr[x][3], p, c, name);
            snprintf(mLevel.mPlayer.syn[p].name, 9, "%s", name);
            proc_game_move_player_active(p, c);
         }
         if (t == PM_GAMEMOVE_TYPE_PLAYER_INACTIVE) {  proc_game_move_player_inactive(             arr[x][2], arr[x][3] ); }
         if (t == PM_GAMEMOVE_TYPE_PLAYER_HIDDEN)   {  proc_game_move_player_hidden(               arr[x][2]            ); }
         if (t == PM_GAMEMOVE_TYPE_SHOT_CONFIG)     {  proc_game_move_shot_config(                 arr[x][2], arr[x][3] ); }
         if (t == PM_GAMEMOVE_TYPE_PLAYER_MOVE)     {  mLevel.mPlayer.set_controls_from_comp_move( arr[x][2], arr[x][3] ); }
      }
   }

   // at this point all the players' controls are set for the frame - save them in bitf
   for (int p=0; p<NUM_PLAYERS; p++)
      if (mLevel.mPlayer.syn[p].active)
      {
         mLevel.mPlayer.syn[p].old_ctrl_bitf = mLevel.mPlayer.syn[p].ctrl_bitf; // move current to old
         mLevel.mPlayer.syn[p].ctrl_bitf = mLevel.mPlayer.comp_move_from_players_current_controls(p); // get new
      }
}

void mwGameMoves::add_game_move2(int frame, int type, int data1, int data2)
{
   arr[entry_pos][0] = frame;
   arr[entry_pos][1] = type;
   arr[entry_pos][2] = data1;
   arr[entry_pos][3] = data2;
   entry_pos++;
}

void mwGameMoves::add_game_move(int frame, int type, int data1, int data2)
{
   // ----------------------------------------------------------------------------------------
   // if just a simple MOVE and not MENU, simply enter the game move
   // ----------------------------------------------------------------------------------------
   if ((type == PM_GAMEMOVE_TYPE_PLAYER_MOVE) && !(data2 & PM_COMPMOVE_MENU))
      add_game_move2(frame, type, data1, data2);


   char msg[1024];
   int p = data1; // alias to improve readability
   int c = data2;

   if (type == PM_GAMEMOVE_TYPE_PLAYER_ACTIVE)
   {
      // convert to new player active type with embedded name
      int t, d1, d2;
      mMiscFnx.val_to_gma(t, d1, d2, p, c, mLevel.mPlayer.syn[p].name);
      add_game_move2(frame, t, d1, d2);
      //printf("add gm p:%d c:%d name:%s nt:%d d1:%d d2:%d \n", p, c, mLevel.mPlayer.syn[p].name, t, d1, d2);
      return;
   }


   if (type == PM_GAMEMOVE_TYPE_SHOT_CONFIG)
   {
      int sc = 0;
      if (mGameState.player_vs_player_shots) sc |= 0b01;
      if (mGameState.player_vs_self_shots)   sc |= 0b10;

      add_game_move2(frame, type, sc, mGameState.player_vs_player_shot_damage);
      return; // to exit immediately
   }

   // -----------------------------------------------------------------------------------------------------------------
   // if we are in level_done_mode 8, all PM_GAMEMOVE_TYPE_PLAYER_MOVE are converted to PM_GAMEMOVE_TYPE_LEVEL_DONE_ACK
   // -----------------------------------------------------------------------------------------------------------------
   if ((mGameState.level_done_mode == 8) && (type == PM_GAMEMOVE_TYPE_PLAYER_MOVE) && (data2))
   {
      if (!has_player_acknowledged(p)) // to prevent multiple acks
         add_game_move2(frame, PM_GAMEMOVE_TYPE_LEVEL_DONE_ACK, p, 0);
      return; // exit immediately
   }



   // --------------------------------------------------------------------------------------
   // PM_COMPMOVE_MENU was pressed - enter PM_GAMEMOVE_TYPE_PLAYER_INACTIVE
   // --------------------------------------------------------------------------------------
   if ((type == PM_GAMEMOVE_TYPE_PLAYER_MOVE) && (data2 & PM_COMPMOVE_MENU))
   {
      // ----------------------------------------------------------------------------------------
      // single player mode quit - do not enter inactive game move (so game can be resumed)
      // ----------------------------------------------------------------------------------------
      if ((mLevel.mPlayer.syn[0].control_method == PM_PLAYER_CONTROL_METHOD_SINGLE_PLAYER) && (mLevel.mPlayer.active_local_player == 0))
      {
         mLoop.state[0] = PM_PROGRAM_STATE_SINGLE_PLAYER_QUIT;
         return;
      }

      // ----------------------------------------------------------------------------------------
      // demo record player quit
      // ----------------------------------------------------------------------------------------
      if ((mLoop.state[1] == PM_PROGRAM_STATE_DEMO_RECORD) && (mLevel.mPlayer.syn[p].control_method == PM_PLAYER_CONTROL_METHOD_SINGLE_PLAYER))
      {
         add_game_move2(frame, PM_GAMEMOVE_TYPE_PLAYER_INACTIVE, p, PM_PLAYER_QUIT_REASON_MENU_KEY);
         return;
      }

      // ----------------------------------------------------------------------------------------
      // local server
      // ----------------------------------------------------------------------------------------
      if (mNetgame.ima_server)
      {
         if (p == 0) // server quitting
         {
            // first set all connected clients to inactive
            for (int p=1; p<NUM_PLAYERS; p++)
               if (mLevel.mPlayer.syn[p].control_method == PM_PLAYER_CONTROL_METHOD_NETGAME_REMOTE)
               {
                  mLevel.mPlayer.syn[p].control_method = PM_PLAYER_CONTROL_METHOD_CLIENT_ORPHAN; // this lets the clients quit gracefully instead of timing out with lost server connection
                  add_game_move2(frame + 10, PM_GAMEMOVE_TYPE_PLAYER_INACTIVE, p, PM_PLAYER_QUIT_REASON_SERVER_ENDED_GAME);
               }

            // then set server to inactive in future
            add_game_move2(frame + 10, PM_GAMEMOVE_TYPE_PLAYER_INACTIVE, 0, PM_PLAYER_QUIT_REASON_SERVER_ENDED_GAME);
            return;
         }
         else // client quitting
         {
            add_game_move2(frame + 2, PM_GAMEMOVE_TYPE_PLAYER_INACTIVE, data1, PM_PLAYER_QUIT_REASON_CLIENT_ENDED_GAME);
            mNetgame.session_close(p, 2); // reason 2 - client quit
            return;
         }
      }

      // ----------------------------------------------------------------------------------------
      // local client quitting
      // ----------------------------------------------------------------------------------------
      if (mNetgame.ima_client)
      {
         // should I do this? or should I just wait for the server to do it??
         add_game_move2(frame + 4, PM_GAMEMOVE_TYPE_PLAYER_INACTIVE, p, PM_PLAYER_QUIT_REASON_CLIENT_ENDED_GAME);
         return;
      }

      sprintf(msg, "Error: menu key not handled...should never get here");
      mInput.m_err(msg);

      // ----------------------------------------------------------------------------------------
      // all other types of quitting
      // ----------------------------------------------------------------------------------------
//      add_game_move2(frame + 4, PM_GAMEMOVE_TYPE_PLAYER_INACTIVE, data1, 64);
//      return;

   }

   // ----------------------------------------------------------------------------------------
   // the normal method of simply entering the game move
   // this is needed (I tried removing it and then server could not drop clients)
   // ----------------------------------------------------------------------------------------
   add_game_move2(frame, type, data1, data2);
}


void mwGameMoves::proc_game_move_shot_config(int shot, int damg)
{
   mGameState.player_vs_player_shots       = shot & 0b01;
   mGameState.player_vs_self_shots         = shot & 0b10;
   mGameState.player_vs_player_shot_damage = damg;
}

void mwGameMoves::proc_game_move_player_hidden(int p)
{
   mLevel.mPlayer.syn[p].paused = 1;
   mLevel.mPlayer.syn[p].paused_type = PM_PLAYER_PAUSED_TYPE_HEADLESS_SERVER;
}



void mwGameMoves::proc_game_move_player_active(int p, int color)
{
   mLevel.mPlayer.syn[p].color = color;

   // player was inactive before and just now changes to active
   if (mLevel.mPlayer.syn[p].active == 0)
   {
      mLevel.mItem.set_player_start_pos(p);
      mLevel.mPlayer.syn[p].active = 1;
      mLevel.mPlayer.loc[p].join_frame = mLoop.frame_num;

//      if ((mNetgame.ima_server) || (mNetgame.ima_client))
      if (mNetgame.active())
         if (p != mLevel.mPlayer.active_local_player) mLevel.mPlayer.syn[p].control_method = PM_PLAYER_CONTROL_METHOD_NETGAME_REMOTE;

      // if player 0 is file play all added players will be too
      if (mLevel.mPlayer.syn[0].control_method == PM_PLAYER_CONTROL_METHOD_DEMO_MODE) mLevel.mPlayer.syn[p].control_method = PM_PLAYER_CONTROL_METHOD_DEMO_MODE;

      if (mLoop.frame_num > 1) // don't show notifications if player was made active at the start of the level
      {
         mScreen.add_player_text_overlay(p, 1);
         mGameEvent.add(PM_GAME_EVENT_PLAYER_JOIN, mLevel.mPlayer.syn[p].x, mLevel.mPlayer.syn[p].y, p, 0, 0, 0);
         if (!mLoop.ff_state) mLog.add(LOG_NET,LOG_NET_SUBTYPE_PLAYER_ACTIVE,p); // Player became ACTIVE!
      }
   }
}


void mwGameMoves::proc_game_move_player_inactive(int p, int reason)
{
   mLevel.mPlayer.loc[p].quit_reason = reason;
   mLevel.mPlayer.loc[p].quit_frame = mLoop.frame_num;

   //printf("f:%d proc_game_move_player_inactive p:%d pa:%d\n", mLoop.frame_num, p, mLevel.mPlayer.syn[p].active);

   if (mLevel.mPlayer.syn[p].active)
   {
      if (!mLoop.ff_state) mLog.add(LOG_NET,LOG_NET_SUBTYPE_PLAYER_INACTIVE,p); // Player became INACTIVE!
      mScreen.add_player_text_overlay(p, 0);
      mGameEvent.add(PM_GAME_EVENT_PLAYER_QUIT, mLevel.mPlayer.syn[p].x, mLevel.mPlayer.syn[p].y, p, 0, 0, 0);
      mLevel.mPlayer.syn[p].active = 0;
      if (mNetgame.ima_server)
      {
         if (p == 0) // local server player quit
         {
            // printf("Local Server Player Quit:%d\n", mLoop.frame_num);
            //if (!mLoop.ff_state) mLog.log_ending_stats_server(LOG_NET_ENDING_STATS);
            if (!mLoop.ff_state) mLog.add(LOG_NET_ENDING_STATS, 0, p);
            mLoop.state[0] = PM_PROGRAM_STATE_SERVER_EXIT;
         }
         else // client quit on server
         {
            // printf("Client Quit on Server:%d\n", mLoop.frame_num);
            //if (!mLoop.ff_state) mLog.log_ending_stats_client(LOG_NET_ENDING_STATS, p);
            if (!mLoop.ff_state) mLog.add(LOG_NET_ENDING_STATS, 1, p);
         }
      }

      if (mNetgame.ima_client)
      {
         if (p == 0) // server quit on client
         {
            // printf("Remote Server Quit:%d\n", mLoop.frame_num);
            mLoop.state[0] = PM_PROGRAM_STATE_CLIENT_EXIT;
         }
         else // a client quit
         {

            if (mLevel.mPlayer.syn[p].control_method == PM_PLAYER_CONTROL_METHOD_CLIENT_LOCAL)
            {
               // printf("Local Client Quit:%d\n", mLoop.frame_num);
               mLoop.state[0] = PM_PROGRAM_STATE_CLIENT_EXIT;
            }

            if (mLevel.mPlayer.syn[p].control_method == PM_PLAYER_CONTROL_METHOD_NETGAME_REMOTE) // remote client quit
            {
               // printf("Remote Client Quit:%d\n", mLoop.frame_num);

            }
         }
      }
   }
}

char* mwGameMoves::get_gm_text2(int gm, int f, int t, int p, int v, char* tmp)
{
   char dsc[80] = {0};
   if (t & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) // new version with embedded name
   {
      int col;
      char name[9] = { 0 };
      mMiscFnx.gma_to_val(mGameMoves.arr[gm][1], mGameMoves.arr[gm][2], mGameMoves.arr[gm][3], p, col, name);
      snprintf(mLevel.mPlayer.syn[p].name, 9, "%s", name);
      sprintf(dsc, " P%d ACTIVE", p);
   }

   if (t == PM_GAMEMOVE_TYPE_PLAYER_HIDDEN)   sprintf(dsc, " P%d HIDDEN", p);
   if (t == PM_GAMEMOVE_TYPE_PLAYER_INACTIVE) sprintf(dsc, " P%d INACTIVE", p);
   if (t == PM_GAMEMOVE_TYPE_LEVEL_DONE_ACK)  sprintf(dsc, " P%d ACK", p);
   if (t == PM_GAMEMOVE_TYPE_PLAYER_MOVE)     sprintf(dsc, " P%d MOVE", p);

   if (t == PM_GAMEMOVE_TYPE_SHOT_CONFIG)
   {
      int pvp = 0;
      int pvs = 0;
      if (p & 0b01) pvp = 1;
      if (p & 0b10) pvs = 1;
      sprintf(dsc, " SHOTS P:%d S:%d D:%d", pvp, pvs, v);
   }

   if (t == PM_GAMEMOVE_TYPE_PLAYER_MOVE)
   {
      strcat(dsc, " [");
      if (v & PM_COMPMOVE_LEFT)  strcat(dsc, "L");
      else                       strcat(dsc, " ");
      if (v & PM_COMPMOVE_RIGHT) strcat(dsc, "R");
      else                       strcat(dsc, " ");
      if (v & PM_COMPMOVE_UP)    strcat(dsc, "U");
      else                       strcat(dsc, " ");
      if (v & PM_COMPMOVE_DOWN)  strcat(dsc, "D");
      else                       strcat(dsc, " ");
      if (v & PM_COMPMOVE_JUMP)  strcat(dsc, "J");
      else                       strcat(dsc, " ");
      if (v & PM_COMPMOVE_FIRE)  strcat(dsc, "F");
      else                       strcat(dsc, " ");
      strcat(dsc, "]");
   }

   if (t & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) t = 1;

   sprintf(tmp, "[%3d][%5d][%d][%d][%2d]%s", gm, f, t, p, v, dsc);
   return tmp;
}



// only does MOVE
char* mwGameMoves::get_gm_text3(int gm, char* tmp)
{
   int f = arr[gm][0];
   int t = arr[gm][1];
   int p = arr[gm][2];
   int v = arr[gm][3];

   char dsc[80] = {0};
   if (t == PM_GAMEMOVE_TYPE_PLAYER_MOVE)
   {
      strcat(dsc, " [");
      if (v & PM_COMPMOVE_LEFT)  strcat(dsc, "L");
      else                       strcat(dsc, " ");
      if (v & PM_COMPMOVE_RIGHT) strcat(dsc, "R");
      else                       strcat(dsc, " ");
      if (v & PM_COMPMOVE_UP)    strcat(dsc, "U");
      else                       strcat(dsc, " ");
      if (v & PM_COMPMOVE_DOWN)  strcat(dsc, "D");
      else                       strcat(dsc, " ");
      if (v & PM_COMPMOVE_JUMP)  strcat(dsc, "J");
      else                       strcat(dsc, " ");
      if (v & PM_COMPMOVE_FIRE)  strcat(dsc, "F");
      else                       strcat(dsc, " ");
      strcat(dsc, "]");

      int eh = mGmInfo.testFire(f, p);
      if (eh == 1) strcat(dsc, "-hit");
      if (eh == 2) strcat(dsc, "-kill");


   }
   sprintf(tmp, "[%5d]%s", f, dsc);


   return tmp;
}


























char* mwGameMoves::get_gm_text(int gm, char* tmp)
{
   int f = arr[gm][0]; // frame
   int t = arr[gm][1]; // type
   int p = arr[gm][2]; // player
   int v = arr[gm][3]; // value
   return get_gm_text2(gm, f, t, p, v, tmp);
}



void mwGameMoves::save_gm_txt(const char *sfname)
{
   // change extension to .txt
   char fname[128];
   sprintf(fname, "%s", sfname);
   ALLEGRO_PATH *path = al_create_path(fname);
   al_set_path_extension(path, ".txt");
   sprintf(fname, "%s", al_path_cstr(path, ALLEGRO_NATIVE_PATH_SEP));

   FILE *filepntr = fopen(fname, "w");
   fprintf(filepntr,"number of entries %d\n", entry_pos);
   fprintf(filepntr,"[ gm][frame][t][p][cm]\n");

   char tmp[100];
   for (int x=0; x<entry_pos; x++)
      fprintf(filepntr, "%s\n", get_gm_text(x, tmp));

   fclose(filepntr);
}


char * mwGameMoves::get_save_txt(int num, char *txt)
{
   if (num == 0) sprintf(txt, "File will be saved");
   if (num == 1) sprintf(txt, "No game moves to save");
   if (num == 2) sprintf(txt, "Never save demo for overworld");
   if (num == 3) sprintf(txt, "Never save demo in demo mode");
   if (num == 4) sprintf(txt, "Never save demo locally for client");
   if (num == 5) sprintf(txt, "Server file transfer disabled");
   return txt;
}


void mwGameMoves::save_gm_make_fn(const char* description, int sendto)
{
   char filename[120];
   const std::string ts = mMiscFnx.timestamp("%Y%m%d-%H%M%S");
   sprintf(filename, "savegame/%s-[%02d]-%s.gm", ts.c_str(), mLevel.play_level, description);
   save_gm(filename, sendto);
}


void mwGameMoves::save_gm_file_select()
{
   char fname[1024];
   sprintf(fname, "savegame/");
   // convert to 'ALLEGRO_FS_ENTRY' (to make fully qualified path)
   ALLEGRO_FS_ENTRY *FS_fname = al_create_fs_entry(fname);
   sprintf(fname, "%s\\", al_get_fs_entry_name(FS_fname));
   //printf("FS_fname:%s\n", fname);
   ALLEGRO_FILECHOOSER *afc = al_create_native_file_dialog(fname, "Save Demo Filename", "*.gm", ALLEGRO_FILECHOOSER_SAVE);

   if (al_show_native_file_dialog(mDisplay.display, afc))
   {
      if (al_get_native_file_dialog_count(afc) == 1)
      {
         sprintf(fname, "%s.gm", al_get_native_file_dialog_path(afc, 0));
         printf("file and path selected:%s\n", fname);
         save_gm(fname, 0);
      }
   }
   else printf("file select cancelled\n");
   al_destroy_native_file_dialog(afc);
}





void mwGameMoves::find_player_info()
{
   printf("find_player_info()\n");
   // looks in the loaded gm file and find all player active and inactive moves

   int am_count = 0;
   int im_count = 0;

//   int par[10][10] = { 0 };

   // first count active and inactive game moves
   for (int x=0; x<entry_pos; x++)
   {
      if (mGameMoves.arr[x][1] &  PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) am_count++;
      if (mGameMoves.arr[x][1] == PM_GAMEMOVE_TYPE_PLAYER_INACTIVE) im_count++;
   }
   printf("player active/inactive moves: %d %d\n", am_count, im_count);
//      if (mGameMoves.arr[x][1] == PM_GAMEMOVE_TYPE_PLAYER_INACTIVE)
}


bool mwGameMoves::does_game_move_contain_player(int i, int p)
{
   // for most game moves player number is here:
   int gm_player = mGameMoves.arr[i][2];

   // for ACTIVE game moves, need to extract player number
   if (mGameMoves.arr[i][1] & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) // new version with embedded name
   {
      int col  = 0;
      char name[9] = { 0 };
      mMiscFnx.gma_to_val(mGameMoves.arr[i][1], mGameMoves.arr[i][2], mGameMoves.arr[i][3], gm_player, col, name);
   }
   if (gm_player == p) return true;
   return false;
}



// return player number of game move or -1 if game move type does not have player number
int mwGameMoves::get_player_num_from_game_move(int i)
{
//   if (mGameMoves.arr[i][1] & PM_GAMEMOVE_TYPE_SHOT_CONFIG) return -1;

   int gm_player = mGameMoves.arr[i][2];

   // for ACTIVE game moves, need to extract player number
   if (mGameMoves.arr[i][1] & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG) // new version with embedded name
   {
      int col  = 0;
      char name[9] = { 0 };
      mMiscFnx.gma_to_val(mGameMoves.arr[i][1], mGameMoves.arr[i][2], mGameMoves.arr[i][3], gm_player, col, name);
   }
   return gm_player;
}



// finds the game move with the highest frame number equal or less than f
int mwGameMoves::find_previous_move_for_player(int p, int f)
{
   // find previous move to copy from
   int max_f = -1;
   int max_i = -1;

   for (int i=0; i<entry_pos; i++)
      if ((arr[i][0] <= f) && (arr[i][0] > max_f) && (arr[i][1] == PM_GAMEMOVE_TYPE_PLAYER_MOVE) && (arr[i][2] == p))
      {
         max_f = arr[i][0];
         max_i = i;
      }
   return max_i;
}


// ensures that flag is set or cleared for player at specific frame
// if game move exists for player at frame, modify
// otherwise create new game move by copying from previous and then modifying flag
void mwGameMoves::set_flag_for_player_at_frame(int f, int p, int flag, bool set_clear)
{
   // finds the game move with the highest frame number equal or less than f
   int prev_move = find_previous_move_for_player(p, f);

   // move already exists
   if ((prev_move != -1) && (arr[prev_move][0] == f))
   {
      if (set_clear) arr[prev_move][3] |=  flag; // set flag
      else           arr[prev_move][3] &= ~flag; // clear flag
   }
   // create new move
   else
   {
      int nd = 0; // default value if no previous move found
      if (prev_move != -1) nd = arr[prev_move][3];
      if (set_clear) nd |= flag;
      else           nd &= ~flag;
      add_game_move2(f, PM_GAMEMOVE_TYPE_PLAYER_MOVE, p, nd);
   }
}




// returns index of game move, or -1 if not found
// if found, the caller can get the frame number with mGameMoves.arr[x][0]
int mwGameMoves::find_first_active_game_move_for_player(int p, int start_frame)
{
   for (int i=0; i<mGameMoves.entry_pos; i++)
      if ((mGameMoves.arr[i][0] >= start_frame) && (mGameMoves.arr[i][1] & PM_GAMEMOVE_TYPE_PLAYER_ACTIVE_FLAG))
      {
         int gm_player;
         int gm_color;
         char gm_name[9] = { 0 };
         mMiscFnx.gma_to_val(mGameMoves.arr[i][1], mGameMoves.arr[i][2], mGameMoves.arr[i][3], gm_player, gm_color, gm_name);
         if (gm_player == p) return i;
      }
   return -1;
}





void mwGameMoves::gma_change_color(int x, int new_color)
{
   int p, c;
   char name[9] = { 0 };
   mMiscFnx.gma_to_val(mGameMoves.arr[x][1], mGameMoves.arr[x][2], mGameMoves.arr[x][3], p, c, name);
   mMiscFnx.val_to_gma(mGameMoves.arr[x][1], mGameMoves.arr[x][2], mGameMoves.arr[x][3], p, new_color, name);
}

void mwGameMoves::gma_change_name(int x, char * new_name)
{
   int p, c;
   char name[9] = { 0 };
   mMiscFnx.gma_to_val(mGameMoves.arr[x][1], mGameMoves.arr[x][2], mGameMoves.arr[x][3], p, c, name);
   mMiscFnx.val_to_gma(mGameMoves.arr[x][1], mGameMoves.arr[x][2], mGameMoves.arr[x][3], p, c, new_name);
}








// checks a single gma for old player active type and converts if found
void mwGameMoves::check_gma(int x)
{
   if (mGameMoves.arr[x][1] == PM_GAMEMOVE_TYPE_PLAYER_ACTIVE)
   {
      // old type only has player and color
      int p = arr[x][2];
      int c = arr[x][3];

      // new type also encodes player name
      char name[16];
      sprintf(name, "Player %d", p);

      // convert to new variables
      int type, d1, d2;
      mMiscFnx.val_to_gma(type, d1, d2, p, c, name);
      arr[x][1] = type;
      arr[x][2] = d1;
      arr[x][3] = d2;

      printf("found old gma -- p:%d c:%d -- new: name:%s type:%d d1:%d d2:%d \n", p, c, name, type, d1, d2);
   }
}


int mwGameMoves::save_gm(const char *fname, int sendto)
{
   char msg[256];
   int ret = 0; // good return by default
   if (entry_pos == 0)              ret = 1; // No game moves to save
   if (mLevel.play_level == 1)      ret = 2; // Never save demo for overworld
   if (mDemoMode.play_mode_active)  ret = 3; // Never save demo when in demo mode
   if (mNetgame.ima_client)         ret = 4; // Never save demo locally for client

   if ((sendto) && (!server_send_files_to_clients)) ret = 5; // trying to send to client and file transfer disabled

   // only log here if file will not be saved
   if (ret) mLog.add(LOG_NET_FILE_TRANSFER, 1, sendto, 0,0,0,0,0,0,0,0,0,0, get_save_txt(ret, msg));
   if (sendto) mNetgame.server_send_srrf_packet(sendto, ret);

   // actually do the save
   if (!ret)
   {
      gm_sort();
      save_gm(fname);

      mLog.add(LOG_NET_FILE_TRANSFER, 2, sendto, 0,0,0,0,0,0,0,0,0,0, fname);

      sprintf(mDemoRecord.last_loaded_demo_file, "%s", fname); // update current loaded demo filename

      //save_gm_txt(fname); // also save as a human readable text file
      if (sendto) mNetgame.server_add_file_to_send(fname, sendto);
   }
   return ret;
}


bool mwGameMoves::save_gm(const char *fname)
{

//   // convert to 'ALLEGRO_FS_ENTRY' (makes fully qualified path)
//   ALLEGRO_FS_ENTRY *FS_fname = al_create_fs_entry(sfname);
//   char fname[256];
//   sprintf(fname, "%s", al_get_fs_entry_name(FS_fname));


   printf("\nSaving gm:%s\n", fname);

   // try to open file for writing
   FILE *file = fopen(fname,"w");
   if (file == NULL)
   {
      printf("Error opening file:%s\n", fname);
      return 0;
   }

   // set version
   HEADER_version = 3;

   // set modified to now
   HEADER_modify_timestamp = mMiscFnx.timestamp_UTC_ISO8601();

   // if HEADER_create_timestamp is not set, set it here
   if (HEADER_create_timestamp.empty())
   {
      printf("HEADER_create_timestamp was not set. Setting to '20260101-000000'\n");
      HEADER_create_timestamp = "20260101-000000";
   }

   // if HEADER_muid is not set, create one here
   if (HEADER_muid.empty())
   {
      HEADER_muid = mMiscFnx.generate_muid();
      printf("HEADER_muid was not set. Setting to '%s'\n", HEADER_muid.c_str());
   }

   HEADER_num_entries = entry_pos;
   HEADER_last_frame = arr[entry_pos-1][0];


   fprintf(file, "%s", "PMSAVEGAME\n");
   fprintf(file,       "MUID:%s\n",                 HEADER_muid.c_str());
   fprintf(file,       "VERSION:%d\n",              HEADER_version);
   fprintf(file,       "CREATE_TIMESTAMP:%s\n",     HEADER_create_timestamp.c_str());
   fprintf(file,       "MODIFY_TIMESTAMP:%s\n",     HEADER_modify_timestamp.c_str());
   fprintf(file,       "LEVEL:%d\n",                HEADER_level);
   fprintf(file,       "LAST_FRAME:%d\n",           HEADER_last_frame);
   fprintf(file,       "GAMEMOVE_NUM_ENTRIES:%d\n", HEADER_num_entries);
   fprintf(file, "%s", "GAMEMOVE_DATA_START:\n");

   for (int x=0; x<entry_pos; x++)
   {
      check_gma(x); // check for old type player active game moves
      fprintf(file,"%d,%d,%d,%d\n", arr[x][0], arr[x][1], arr[x][2], arr[x][3] );
   }

   fclose(file);

   // convert to 'ALLEGRO_FS_ENTRY' (makes fully qualified path)
   ALLEGRO_FS_ENTRY *FS_fname = al_create_fs_entry(fname);
   char fp[512];
   sprintf(fp, "%s", al_get_fs_entry_name(FS_fname));

   // create path so I can retrieve filename
   ALLEGRO_PATH *path = al_create_path(fp);
   char fn[256];
   sprintf(fn, "%s", al_get_path_filename(path));

   if (mNetgame.ima_server) add_gm_to_db(fn);

   return 1;
}




































void mwGameMoves::print_header()
{
   printf("Filename            :%s\n",   last_loaded_gm_filename);
   printf("MUID                :%s\n",   HEADER_muid.c_str());
   printf("VERSION             :%d\n",   HEADER_version);
   printf("CREATE_TIMESTAMP    :%s\n",   HEADER_create_timestamp.c_str());
   printf("MODIFY_TIMESTAMP    :%s\n",   HEADER_modify_timestamp.c_str());
   printf("LEVEL               :%d\n",   HEADER_level);
   printf("LAST_FRAME          :%d\n",   HEADER_last_frame);
   printf("GAMEMOVE_NUM_ENTRIES:%d\n",   HEADER_num_entries);
}



// ------------------------------------------------------------------------------------------------------
// ---------- load file routines ------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------------

bool mwGameMoves::parse_header_line(const char * buf)
{
   // convert to string
   std::string line(buf);

   // remove any CR or LF from end of line
   while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) line.pop_back();

   // Find the position of the token
   size_t pos = line.find(':');

   // Check if the token was found
   if (pos != std::string::npos)
   {
      // Extract the part before the token
      std::string key = line.substr(0, pos);

      // Extract the part after the token ( adding 1 to pos skips the token itself)
      std::string val = line.substr(pos + 1);

      // printf("key:'%s' val:'%s'\n", key.c_str(), val.c_str());

      if (!val.empty())
      {
         if (key == "VERSION")              HEADER_version = std::stoi(val);
         if (key == "MUID")                 HEADER_muid = val;
         if (key == "CREATE_TIMESTAMP")     HEADER_create_timestamp = val;
         if (key == "MODIFY_TIMESTAMP")     HEADER_modify_timestamp = val;
         if (key == "LEVEL")                HEADER_level = std::stoi(val);
         if (key == "LAST_FRAME")           HEADER_last_frame = std::stoi(val);
         if (key == "GAMEMOVE_NUM_ENTRIES") HEADER_num_entries = std::stoi(val);

         // for old v2
         if (key == "GAME_DATA_NUM_ENTRIES") HEADER_num_entries = std::stoi(val);

      }
      else
      {
         if (key == "GAMEMOVE_DATA_START") return false;

         // for old v2
         if (key == "GAME_DATA_START") return false;

      }
   }
   return true;
}


// load level from integer level number
int mwGameMoves::load_demo_level(int lev)
{
   char msg[256];
   sprintf(msg, "savegame/demo/lev%03d.gm", lev);
   return load_gm(msg);
}

// prompts for filename
int mwGameMoves::load_gm_file_select()
{
   //printf("mwGameMoves::load_gm_file_select()\n" );

   int good_load = 0;

   // starting dir
   char fname[1024];
//   sprintf(fname, "savegame/");
   sprintf(fname, "savegame/demo/TAS");


   //printf("last level loaded: %s\n", last_loaded_gm_filename );

   // get path from last loaded gm
   ALLEGRO_PATH *path = al_create_path_for_directory(last_loaded_gm_filename);
   if (al_get_path_num_components(path))
   {
      al_remove_path_component(path, -1);
      //printf("path: %s\n", al_path_cstr(path, ALLEGRO_NATIVE_PATH_SEP));
      sprintf(fname, "%s", al_path_cstr(path, ALLEGRO_NATIVE_PATH_SEP));
   }

   // convert to 'ALLEGRO_FS_ENTRY' (to make fully qualified path)
   ALLEGRO_FS_ENTRY *FS_fname = al_create_fs_entry(fname);
   sprintf(fname, "%s\\", al_get_fs_entry_name(FS_fname));
   //printf("FS_fname:%s\n", fname);

   ALLEGRO_FILECHOOSER *afc = al_create_native_file_dialog(fname, "Run Demo Filename", "*.gm", 0);

   if (al_show_native_file_dialog(mDisplay.display, afc))
   {
      if (al_get_native_file_dialog_count(afc) == 1)
      {
         sprintf(fname, "%s", al_get_native_file_dialog_path(afc, 0));
         printf("file and path selected:%s\n", fname);
         if (load_gm(fname)) good_load = 1;
      }
   }
   else printf("file select cancelled\n" );
   al_destroy_native_file_dialog(afc);
   return good_load;
}


// this is the function that actually loads the gm from the full file path
// -------------------------------------------------------------------------
int mwGameMoves::load_gm(const char *sfname, bool fillGmInfo)
{
   // convert to 'ALLEGRO_FS_ENTRY' (also makes fully qualified path)
   ALLEGRO_FS_ENTRY *FS_fname = al_create_fs_entry(sfname);
   if (!al_fs_entry_exists(FS_fname))
   {
      printf("%s does not exist\n", al_get_fs_entry_name(FS_fname));
      return 0;
   }

   char fname[256];
   sprintf(fname, "%s", al_get_fs_entry_name(FS_fname));
   FILE *file = fopen(fname, "r");
   if (file == NULL)
   {
      printf("Error opening file:%s\n", fname);
      return 0;
   }
   //printf("\nLoading gm: '%s'\n", fname);

   // clear the game moves array
   initialize();

   // save filename
   sprintf(last_loaded_gm_filename, "%s", fname);

   int read_last_frame = 0;

   char buffer[1024];
   fgets(buffer, 100, file);
   if (strncmp(buffer, "PMSAVEGAME", 10) == 0)
   {
      // read lines up to end of header
      bool read_header = 1;
      while ((read_header) && (fgets(buffer, 100, file)))
         read_header = parse_header_line(buffer);
      if (HEADER_num_entries)
         for (int x=0; x<HEADER_num_entries; x++)
            if (fscanf(file, "%d,%d,%d,%d\n", &arr[x][0], &arr[x][1], &arr[x][2], &arr[x][3]) > 0) read_last_frame = arr[x][0];
   }
   fclose(file);

   if (HEADER_num_entries == 0)
   {
      printf("Error! No game move entries found\n");
      print_header();
      initialize();
      return 0;
   }

   entry_pos = HEADER_num_entries;

   int trigger_resave = 0;

   // if HEADER_last_frame was not set from header, set it here from the last frame read
   if (HEADER_last_frame == 0)
   {
      printf("Last frame not set from header, setting to:%d\n", read_last_frame);
      HEADER_last_frame = read_last_frame;
      if (HEADER_last_frame == 0)
      {
         printf("Error! HEADER_last_frame:0\n");
         print_header();
         initialize();
         return 0;
      }
      else trigger_resave = 1;
   }

   if (HEADER_level == 0) printf("Error! Level number not set from header!\n");

   // if HEADER_create_timestamp was not set from header, set it here
   if (HEADER_create_timestamp.empty())
   {
      printf("HEADER_create_timestamp was not set. Setting to '20260101-000000'\n");
      HEADER_create_timestamp = "20260101-000000";
      trigger_resave = 1;
   }

   // if HEADER_muid was not set from header, create one here
   if (HEADER_muid.empty())
   {
      HEADER_muid = mMiscFnx.generate_muid();
      printf("HEADER_muid was not set. Setting to '%s'\n", HEADER_muid.c_str());
      trigger_resave = 1;
   }

   if (HEADER_version < 3)
   {
      printf("Loaded old version of file: %s  --  resaving as new version\n", fname);
      trigger_resave = 1;
   }

   if (trigger_resave)
   {
      printf("Resave triggered, resaving:%s\n", fname);
      print_header();
      save_gm(fname);
   }

   mLevel.play_level = HEADER_level; // set play level
   mDemoMode.last_frame = HEADER_last_frame;
   sprintf(mDemoRecord.last_loaded_demo_file, "%s", fname);

   // just counts and lists active and inactive game moves
   // find_player_info();

//   printf("Loaded gm file:%s\n", fname);

   status = 2;

   // does this run every time? no
   if (fillGmInfo) mGmInfo.fill();

   // why do this with every load? was it a temporary thing?
   //add_gm_to_db(fname);

   return 1;
}


// called only from save_gm() and only if (mNetgame.ima_server)
void mwGameMoves::add_gm_to_db(const char *fname)
{
   printf("\nAdd_gm_to_db\n");

   // first convert HEADER_create_timestamp and HEADER_last_frame to dt_start, dt_end, duration
   char dts[32] = {0};
   char dte[32] = {0};

   // use HEADER_create_timestamp as is for dts
   sprintf(dts, "%s", HEADER_create_timestamp.c_str());

   // get duration from last frame
   int dur = HEADER_last_frame / 40;

   // create stringstream 'ss' from dts
   std::stringstream ss(dts);

   // create struct tm 'timestart'
   struct tm timestart = {};

   // push ss into get_time, which will convert based on format and put in timestart
   ss >> std::get_time(&timestart, "%Y-%m-%dT%H:%M:%S");
   if (ss.fail()) printf("Error parsing time\n");


   // add duration to timestart
   timestart.tm_sec += dur;

   // normalize the struct
   mktime(&timestart);

   // put the result in dte
   strftime(dte, sizeof(dte), "%Y-%m-%dT%H:%M:%S", &timestart);

//   printf("dts:'%s'\n", dts);
//   printf("dte:'%s'\n", dte);
//   printf("dur:%d\n", dur);


   // check if muid already exists
   char sql[500];
   sprintf(sql, "SELECT COUNT(*) FROM gm WHERE muid='%s'", HEADER_muid.c_str());
   if (mSql.execute_sql_and_return_one_int(sql, mSql.db_sessions))
   {
      printf("muid: '%s' exists  --  not inserting\n", HEADER_muid.c_str());
   }
   else
   {
      printf("muid: '%s' does not exist  --  inserting\n", HEADER_muid.c_str());
      sprintf(sql, "INSERT INTO gm (muid, filename, dt_start, dt_end, duration, level, num_entries) \
                             VALUES( '%s', '%s',     '%s',     '%s',   %d,       %d,    %d)" ,
                                     HEADER_muid.c_str(), fname, dts, dte, dur, HEADER_level, HEADER_num_entries);
      //printf("sql:%s\n", sql);
      mSql.execute_sql(sql, mSql.db_sessions);
      create_gm_session_links();
   }
}


// iterates all players with valid session_muid
// calls 'create_gm_session_link(int session_id)' to create links to the current HEADER_muid
void mwGameMoves::create_gm_session_links()
{
   if (mNetgame.ima_server)
      for (int p=1; p<8; p++)
         if (mNetgame.does_player_have_valid_session_muid(p)) create_gm_session_link(mLevel.mPlayer.loc[p].session_muid);
}



// creates a link from the passed 'session_id' to the current HEADER_muid
// first checks if the link already exists
void mwGameMoves::create_gm_session_link(std::string session_muid)
{
   //printf("create_gm_session_link(%s\n", session_muid.c_str());

   char sql[500];
   sprintf(sql, "SELECT COUNT(*) FROM gm_sessions WHERE gm_muid='%s' AND session_muid='%s'", HEADER_muid.c_str(), session_muid.c_str());
   if (mSql.execute_sql_and_return_one_int(sql, mSql.db_sessions)) printf("link exists: gm_muid: %s session_muid: %s\n", HEADER_muid.c_str(), session_muid.c_str());
   else
   {
      sprintf(sql, "INSERT INTO gm_sessions (gm_muid, session_muid) VALUES('%s', '%s')", HEADER_muid.c_str(), session_muid.c_str());

//      sprintf(sql, "INSERT INTO gm_sessions (id, gm_muid, session_muid) VALUES(NULL, '%s', '%s')", HEADER_muid.c_str(), session_muid.c_str());
      printf("sql:%s\n", sql);
      mSql.execute_sql(sql, mSql.db_sessions);
   }

   //printf("create_gm_session_link end\n");




}

