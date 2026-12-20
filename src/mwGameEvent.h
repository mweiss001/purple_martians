// mwGameEvent.h

#define PM_GAME_EVENT_PLAYER_SHOOTS          1
#define PM_GAME_EVENT_EXPLOSION              2
#define PM_GAME_EVENT_UNLOCKED_EXIT          4
#define PM_GAME_EVENT_JUMP                   5
#define PM_GAME_EVENT_PLAYER_JOIN            6
#define PM_GAME_EVENT_PLAYER_QUIT            7
#define PM_GAME_EVENT_PLAYER_DIED            8
#define PM_GAME_EVENT_TALLY_DAMAGE           11
#define PM_GAME_EVENT_SHOW_DAMAGE            12

#define PM_GAME_EVENT_KEY                    20
#define PM_GAME_EVENT_SWITCH                 21
#define PM_GAME_EVENT_DOOR                   22
#define PM_GAME_EVENT_LOCKED_EXIT            23
#define PM_GAME_EVENT_SPRING                 24
#define PM_GAME_EVENT_BOMB                   25
#define PM_GAME_EVENT_ROCKET                 26
#define PM_GAME_EVENT_COIN                   27
#define PM_GAME_EVENT_BONUS                  28

#define PM_GAME_EVENT_PLAYER_HURT_BY_PLAYER  40
#define PM_GAME_EVENT_PLAYER_HURT_BY_ENEMY   41
#define PM_GAME_EVENT_PLAYER_KILLED_ENEMY    42
#define PM_GAME_EVENT_PLAYER_SHOT_ENEMY      43

/*  list of events
---------------------------------------
num   snd    msg   z1     z2     z3     z4     description
 1     0      -    p      b                    player fires shot
 2     5      -    dr                          explosion
 4     4      -    p                           unlocked exit
 5     -      -    p                           jump

 6     -     yes   p                           player joined
 7     -     yes   p                           player quit
 8     1     yes   p                           player died

11     -      -    p      type          dmg    tally raw damage
12     7     yes   p      type          tally  show damage

20     4     yes   p      tile                 key
21     -     yes   p      tile                 switch
22     4     yes   p      i      color? 1?     door
23     -     yes   p      i      el            locked exit
24     9     yes   p      i                    spring
25     -     yes   p      dr     fl     rd     bomb
26     -     yes   p      i                    rocket
27     2     yes   p                           purple coin
28     -     yes   p             type   health bonus

40     6     yes   dp     p      type   dmg    player hurt by player
41     6     yes   p      etype  type   dmg    player hurt by enemy
42     8     yes   p      e      etype  bmul   player killed enemy
43     -      -    p      e      hc     actfr  player shot enemy

*/


struct game_event
{
   int frame;
   int processed;
   int ev;
   int x;
   int y;
   int z1;
   int z2;
   int z3;
   int z4;
};

class mwGameEvent
{
   public:
   std::vector<game_event> game_events;

   bool exists(int frame, int ev, int x, int y, int z1, int z2, int z3, int z4);
   void add(int ev, int x, int y, int z1, int z2, int z3, int z4);
   void process();

   struct game_event last_20[20]{};
   void client_add();
   void fill_last_20();

};
extern mwGameEvent mGameEvent;
