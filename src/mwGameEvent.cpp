// mwGameEvent.cpp

#include "pm.h"
#include "mwGameEvent.h"
#include "mwBottomMessage.h"
#include "mwSound.h"
#include "mwLoop.h"
#include "mwDisplay.h"
#include "mwGmInfo.h"
#include "mwLevel.h"
#include "mwMain.h"
#include "mwSql.h"


mwGameEvent mGameEvent;

void mwGameEvent::add(int ev, int x, int y, int z1, int z2, int z3, int z4)
{
   // do not do anything if replaying
   if (mLoop.ff_state) return;


   bool add_to_vector = false;
   if (ev == PM_GAME_EVENT_PLAYER_DIED)         add_to_vector = true;
   if (ev == PM_GAME_EVENT_COIN)                add_to_vector = true;
   if (ev == PM_GAME_EVENT_PLAYER_KILLED_ENEMY) add_to_vector = true;
   if (ev == PM_GAME_EVENT_PLAYER_SHOT_ENEMY)   add_to_vector = true;
   if (add_to_vector) game_events.push_back({ mLoop.frame_num, ev, x, y, z1, z2, z3, z4 });

   if (!mMain.headless_server)
   {
      if (ev == PM_GAME_EVENT_TALLY_DAMAGE) // tally raw damage
      {
         int p = z1;
         float damage = (float)z4 / 100; // damage
         mLevel.mPlayer.loc[p].damage_type = z2;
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

      if (mBottomMessage.display_enable) mBottomMessage.add(ev, x, y, z1, z2, z3, z4); // send event to bmsg add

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
         switch (ev)
         {
            // al_play_sample(ALLEGRO_SAMPLE *spl, float gain, float pan, float speed, ALLEGRO_PLAYMODE loop, ALLEGRO_SAMPLE_ID *ret_id)
            case  PM_GAME_EVENT_PLAYER_SHOOTS:
               //al_play_sample(snd[0], 0.71, 0, .8, ALLEGRO_PLAYMODE_ONCE, NULL);
               al_play_sample(mSound.snd[0], 0.81, 0, .7, ALLEGRO_PLAYMODE_ONCE, NULL);
            break;

            case PM_GAME_EVENT_EXPLOSION: // explosion
               al_play_sample(mSound.snd[5], .78, 0, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
            break;

            case PM_GAME_EVENT_KEY: case PM_GAME_EVENT_DOOR: case PM_GAME_EVENT_UNLOCKED_EXIT: // la dee dah (key, door, unlocked exit)
               if (mSound.sample_delay[4]+30 < mLoop.frame_num)
               {
                  mSound.sample_delay[4] = mLoop.frame_num;
                  al_play_sample(mSound.snd[4], 0.78, 0, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
               }
            break;

            case PM_GAME_EVENT_SPRING: // sproingy
               al_play_sample(mSound.snd[9], 1, 0, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
            break;

            case PM_GAME_EVENT_COIN: // purple coin
              if (mSound.sample_delay[2]+30 < mLoop.frame_num)
               {
                  mSound.sample_delay[2] = mLoop.frame_num;
                  al_play_sample(mSound.snd[2], 0.78, 0, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
               }
            break;

            case PM_GAME_EVENT_PLAYER_HURT_BY_PLAYER: case PM_GAME_EVENT_PLAYER_HURT_BY_ENEMY: // player got hurt
               al_play_sample(mSound.snd[6], 0.5, 0, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
            break;

            case PM_GAME_EVENT_SHOW_DAMAGE: // player took damage
               if (mSound.sample_delay[7]+14 < mLoop.frame_num)
               {
                  mSound.sample_delay[7] = mLoop.frame_num;
                  al_play_sample(mSound.snd[7], 0.5, 0, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
               }
            break;
            case PM_GAME_EVENT_PLAYER_KILLED_ENEMY: // enemy killed
               al_play_sample(mSound.snd[8], 0.5, 0, 1.2, ALLEGRO_PLAYMODE_ONCE, NULL);
            break;
            case PM_GAME_EVENT_PLAYER_DIED: // d'Oh (player died)
               al_play_sample(mSound.snd[1], 1, 0, 1, ALLEGRO_PLAYMODE_ONCE, NULL);
            break;
         }
      }
   }
}

/*

master list of events

num snd msg description
 1   0   -  player fires shot
 2   5   -  explosion
 4   4   -  unlocked exit
 5   -   -  jump

 6   -  yes player joined
 7   -  yes player quit
 8   1  yes player died

11   -   -  tally raw damage
12   7  yes show damage

20   4  yes key
21   -  yes switch
22   4  yes door
23   -  yes locked exit
24   9  yes spring
25   -  yes bomb
26   -  yes rocket
27   2  yes purple coin
28   -  yes bonus

40   6  yes player hurt by player
41   6  yes player hurt by enemy
42   8  yes player killed enemy
43   -  no  player shot enemy

*/

