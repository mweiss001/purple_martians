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





struct game_event
{
   int frame;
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
   void add(int ev, int x, int y, int z1, int z2, int z3, int z4);
   std::vector<game_event> game_events;
};
extern mwGameEvent mGameEvent;


