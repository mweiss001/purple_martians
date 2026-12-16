// mwLoop.h

class mwLoop
{
   public:

   mwLoop(); // default constructor
   void initialize();

   int state[8] = {0};

   char state_names[50][80];

   const char* quit_action_names[4] = {"QUIT", "MENU", "OVERWORLD", "SETTINGS" };

   // 20261002 the only things that are used are 0 or 1
   // 2 is set but never used
   // 0 is used to immediately quit to command line, if started from there to play demo
   const char* done_action_names[3] = {"QUIT", "MENU", "OVERWORLD" };


   int quit_action = 0;
   int done_action = 0;

   int top_menu_sel = 3;
   int main_loop_exit = 0;

   // temp testing variables
   int pct_x = 0;
   int pct_y = 0;

   int autosave_level_editor_state;
   int level_editor_running;
   int help_screens_running;
   int visual_level_select_running;

   int show_debug_overlay;


   // frame_speed, frames per second, frame_num stuff
   int frame_speed = 40;
   int frame_num;
   int speed_control_lock = 0;
   int reset_frame_speed_at_program_start = 1;
   int eco_draw = 0;


   double frame_start_timestamp = 0;

   // some global strings
   char local_hostname[80];
   char pm_version_string[80];
   char al_version_string[80];

   int ff_state; // if fast forwarding, do not resend game events


   int load_and_setup_level(int level, int type);

   void move_frame();
   void loop_frame(int);

   void initialize_graphs();

   void add_local_cpu_data(double cpu);

   void game_menu();

   void proc_program_state_change();

   void main_loop();



   // mwLoopRemoteControl.cpp
   int remote_graphs_width = 600;
   int remote_graphs_height = 400;
   int remote_frames_since_last_rctl_sent = 0;
   void column_header_button(int i, int &x, int y, const char * name, bool &changed);
   void remote_control_loop();



};
extern mwLoop mLoop;

