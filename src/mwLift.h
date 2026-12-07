// mwLift.h
#ifndef MWLIFT_H
#define MWLIFT_H
#include "mwRect.h"

struct lift
{
   float x;
   float y;
   float xinc;
   float yinc;
   float w;
   float h;
   float winc;
   float hinc;

   int8_t active;
   int8_t mode;

   int16_t mode_countdown_timer;
   int16_t mode_reset_value;

   int16_t draw_mode;
   int16_t draw_mode_val1;
   int16_t draw_mode_val2;
   int16_t draw_mode_val3;
   int16_t draw_mode_val4;

   int8_t current_step;
   int8_t num_steps;
   int16_t limit_counter;
   int16_t limit_type;

   char lift_name[40];
};

struct lift_step
{
   int32_t flags;
   int8_t type;
   int8_t color;
   int16_t x;
   int16_t y;
   int16_t w;
   int16_t h;
   int16_t val;
};


// forward declaration
class mwLevel;


class mwLift
{
private:
   mwLevel& m_parent; // Store a reference to parent

public:
   mwLift(mwLevel& parent) : m_parent(parent) { initialize(); } // default constructor

   void initialize();
   struct lift      cur[NUM_LIFTS];
   struct lift_step stp[NUM_LIFTS][40];
   char lift_step_type_name[10][10];

   void copy_lift_from_other_instance(int l, const mwLift &other, int other_l);


   // these are used in the game
   void move_lifts(int ignore_prox);
   void next_step(int l);


   void set_lift_to_step(int l, int s);


   bool is_player_riding_lift(int l, int &pr);


   int lift_check_prox(int l, int pd);
   void set_lift_xyinc(int l, int step);

   // these are used by both to draw
   void draw_lift_line(int l);
   void draw_lift(int l, mwRect<float> lr);
   void draw_lifts();

   void fill_rect_with_area_from_level(mwRect<float> r, float x, float y, float w, float h);



   // this is used when loading and saving level and after run lifts in level editor, sets all lifts to step 0
   void lift_setup();

   // used in level editor only

   void clear_lifts();
   void clear_lift(int l);
   void clear_lift_step(int l, int s);


   int get_empty_lift();
   int create_lift();
   void erase_lift(int lift);


   void delete_lift_step(int l, int s);

   void construct_lift_step(int l, int s, int type, int val);



   void show_all_lifts();
   int get_num_lifts();
   int get_next_lift(int l);
   int get_prev_lift(int l);

   void set_size_from_previous_step(int l, int s);

   int find_previous_move_step(int l, int s);
   int find_previous_step(int l, int s);



   void move_lift_step(int l, int s);
   int get_new_lift_step(int l, int s);
   int insert_lift_step(int l, int s);
   void insert_steps_until_quit(int l, int s);
   void set_all_steps(int l, int s, int what);
   void step_popup_menu(int l, int s);
   int draw_current_step_buttons(int x1, int x2, int y, int l, int s, int d);
   void draw_step_button(int xa, int xb, int ty1, int ty2, int l, int s, int rc, int d);
   int draw_steps(int x1, int x2, int y, int lift, int current_step, int highlight_step, int d);

};

#endif //PM_MWLIFT_H