// mwHelp.h


#define PM_HELP_MAX_LINES 10000
#define PM_HELP_MAX_LINE_LENGTH 200


class mwHelp
{
   public:
   void help(const char *topic);

   int help_bitmap_reload = 1;

   private:
   void load_help();

   char help_string[PM_HELP_MAX_LINES][PM_HELP_MAX_LINE_LENGTH];
   int line_count;


   char section_names[80][80];
   int section_first_lines[80];
   int num_sections;

};
extern mwHelp mHelp;



