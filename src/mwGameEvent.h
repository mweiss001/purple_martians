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
num   snd    msg    description
 1     0      -     player fires shot
 2     5      -     explosion
 4     4      -     unlocked exit
 5     -      -     jump

 6     -     yes    player joined
 7     -     yes    player quit
 8     1     yes    player died

11     -      -     tally raw damage
12     7     yes    show damage

20     4     yes    key
21     -     yes    switch
22     4     yes    door
23     -     yes    locked exit
24     9     yes    spring
25     -     yes    bomb
26     -     yes    rocket
27     2     yes    purple coin
28     -     yes    bonus

40     6     yes    player hurt by player
41     6     yes    player hurt by enemy
42     8     yes    player killed enemy
43     -      -     player shot enemy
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
