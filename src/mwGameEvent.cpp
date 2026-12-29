// mwGameEvent.cpp

#include "pm.h"
#include "mwGameEvent.h"
#include "mwBottomMessage.h"
#include "mwSound.h"
#include "mwLoop.h"
#include "mwLevel.h"
#include "mwMain.h"
#include "mwMiscFnx.h"
#include "mwNetgame.h"

mwGameEvent mGameEvent;


// called from many places in code to add game_events to vector
void mwGameEvent::add(int ev, int x, int y, int z1, int z2, int z3, int z4)
{
   // clients do not add directly to vector
   if (mNetgame.ima_client) return;

   if (exists(mLoop.frame_num, ev, x, y, z1, z2, z3, z4)) return;
   else game_events.push_back({ mLoop.frame_num, 0, ev, x, y, z1, z2, z3, z4 });
}

// check if a matching game_event already exists in the vector
bool mwGameEvent::exists(int frame, int ev, int x, int y, int z1, int z2, int z3, int z4)
{
   for (const auto& gm : game_events)
      if (gm.frame == frame)
         if (gm.ev == ev)
            if (gm.x == x)
               if (gm.y == y)
                  if (gm.z1 == z1)
                     if (gm.z2 == z2)
                        if (gm.z3 == z3)
                           if (gm.z4 == z4) return true;
   return false;
}


// process game_events in vector
void mwGameEvent::process()
{
   if (mMain.headless_server) return;

   for (auto& gm : game_events)
      if (!gm.processed)
      {
         gm.processed = 1;

         // if event is more than 0.5 seconds old, do nothing
         if (gm.frame < mLoop.frame_num - 20) return;


         if (gm.ev == PM_GAME_EVENT_TALLY_DAMAGE) // tally raw damage
         {
            int p = gm.z1;
            float damage = (float)gm.z4 / 100; // damage
            mLevel.mPlayer.loc[p].damage_type = gm.z2;
            if (mLevel.mPlayer.loc[p].damage_holdoff > mLoop.frame_num+20) mLevel.mPlayer.loc[p].damage_holdoff = mLoop.frame_num + 20; // if holdoff is too far in future (this is where it is reset)
            if (mLevel.mPlayer.loc[p].damage_holdoff < mLoop.frame_num) // triggered and not in holdoff
            {
               mLevel.mPlayer.loc[p].damage_holdoff = mLoop.frame_num + 20; // set holdoff
               mLevel.mPlayer.loc[p].damage_tally = damage; // init tally with current damage
            }
            if (mLevel.mPlayer.loc[p].damage_holdoff > mLoop.frame_num) // triggered and in holdoff
            {
               mLevel.mPlayer.loc[p].damage_tally += damage; // inc tally with current damage
            }
         }


         if (mBottomMessage.display_enable) mBottomMessage.add(gm.ev, gm.x, gm.y, gm.z1, gm.z2, gm.z3, gm.z4); // send event to bmsg add

         if ((mSound.sound_on) && (!mSound.mute))
         {
               /*  sample numbers
               0 - player shoots
               1 - d'OH
               2 - bonus
               3 - hiss
               4 - la dee dah  door, key, exit
               5 - explosion
               6 - grunt 1 shot
               7 - grunt 2 hit
               8 - enemy killed  */

            // find distance from local player
            float xlen = mLevel.mPlayer.syn[mLevel.mPlayer.active_local_player].x - gm.x;
            float ylen = mLevel.mPlayer.syn[mLevel.mPlayer.active_local_player].y - gm.y;
            float dist = sqrt(pow(xlen, 2) + pow(ylen, 2));

            float gain = mMiscFnx.map_range<float>(dist, 0, 2900, 1.0, 0.3);
            //printf("hd:%f gain:%f \n", hy_dist, gain);

            float pan = mMiscFnx.map_range<float>(xlen, 1000, -1000, -1.0, 1.0);
            if (pan < -1.0) pan = -1.0;
            if (pan >  1.0) pan =  1.0;
            //printf("xlen:%f pan:%f \n", xlen, pan);

            switch (gm.ev)
            {

               // al_play_sample(ALLEGRO_SAMPLE *spl, float gain, float pan, float speed, ALLEGRO_PLAYMODE loop, ALLEGRO_SAMPLE_ID *ret_id)

               case PM_GAME_EVENT_PLAYER_SHOOTS:
                  al_play_sample(mSound.snd[0], gain * 0.81, pan, .7, ALLEGRO_PLAYMODE_ONCE, NULL);
               break;

               case PM_GAME_EVENT_EXPLOSION:
                  al_play_sample(mSound.snd[5], gain * .78, pan, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
               break;

               case PM_GAME_EVENT_KEY: case PM_GAME_EVENT_DOOR: case PM_GAME_EVENT_UNLOCKED_EXIT: // la dee dah (key, door, unlocked exit)
                  if (mSound.sample_delay[4]+30 < mLoop.frame_num)
                  {
                     mSound.sample_delay[4] = mLoop.frame_num;
                     al_play_sample(mSound.snd[4], gain * 0.78, pan, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
                  }
               break;

               case PM_GAME_EVENT_SPRING:
                  al_play_sample(mSound.snd[9], gain * 1, pan, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
               break;

               case PM_GAME_EVENT_COIN:
                 if (mSound.sample_delay[2]+30 < mLoop.frame_num)
                  {
                     mSound.sample_delay[2] = mLoop.frame_num;
                     al_play_sample(mSound.snd[2], gain * 0.78, pan, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
                  }
               break;

               case PM_GAME_EVENT_PLAYER_HURT_BY_PLAYER: case PM_GAME_EVENT_PLAYER_HURT_BY_ENEMY:
                  al_play_sample(mSound.snd[6], 0.5, pan, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
               break;

               case PM_GAME_EVENT_SHOW_DAMAGE:
                  if (mSound.sample_delay[7]+14 < mLoop.frame_num)
                  {
                     mSound.sample_delay[7] = mLoop.frame_num;
                     al_play_sample(mSound.snd[7], gain * 0.5, pan, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
                  }
               break;
               case PM_GAME_EVENT_PLAYER_KILLED_ENEMY:
                  al_play_sample(mSound.snd[8], gain * 0.5, pan, 1.2, ALLEGRO_PLAYMODE_ONCE, NULL);
               break;
               case PM_GAME_EVENT_PLAYER_DIED:
                  al_play_sample(mSound.snd[1], gain * 1, pan, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
               break;
            }
      }
   }
}


// called by server to fill last_20 array before sending to client
void mwGameEvent::fill_last_20()
{
   // clear
   for (int i=0; i<20; i++) last_20[i] = {};

   // get min of vector size and 20
   size_t count = std::min<size_t>(20, game_events.size());

   // copies last 20 (or size) elements from vector to array
   std::copy(game_events.end() - count, game_events.end(), std::begin(last_20));
}


// called by client after receiving state to add game_events to vector
void mwGameEvent::client_add()
{
   // only add if ev != 0 and does not already exist
   for (int i=0; i<20; i++)
      if ((last_20[i].ev) && (!exists(last_20[i].frame, last_20[i].ev, last_20[i].x, last_20[i].y, last_20[i].z1, last_20[i].z2, last_20[i].z3, last_20[i].z4)))
         game_events.push_back({ last_20[i].frame, 0, last_20[i].ev, last_20[i].x, last_20[i].y, last_20[i].z1, last_20[i].z2, last_20[i].z3, last_20[i].z4 });
}


