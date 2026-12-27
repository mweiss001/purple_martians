// mwConfig.cpp

#include "pm.h"
#include "mwConfig.h"
#include "mwBitmapTools.h"
#include "mwLog.h"
#include "mwSound.h"
#include "mwSettings.h"
#include "mwNetgame.h"
#include "mwLogo.h"
#include "mwBottomMessage.h"
#include "mwDemoMode.h"
#include "mwDisplay.h"
#include "mwEditorMain.h"
#include "mwGameEvent.h"
#include "mwLoop.h"
#include "mwLevel.h"
#include "mwInput.h"
#include "mwMain.h"
#include "mwScreen.h"
#include "mwGameMoves.h"
#include "mwGameState.h"

mwConfig mConfig;


void mwConfig::create_config()
{
   ALLEGRO_CONFIG * cfg = al_create_config();
   al_add_config_section(cfg, "SCREEN");
   al_add_config_section(cfg, "SOUND");
   al_add_config_section(cfg, "GAME");
   al_add_config_section(cfg, "GAMECONTROLS");
   al_add_config_section(cfg, "FUNCTIONKEYS");
   al_add_config_section(cfg, "NETWORK");
   al_add_config_section(cfg, "DEMO");
   al_add_config_section(cfg, "LEVEL_STATS");
   al_add_config_section(cfg, "LEVEL_EDITOR");
   al_add_config_section(cfg, "SETTINGS");
   al_add_config_section(cfg, "BMSG");
   al_add_config_section(cfg, "LOGGING");
   al_add_config_section(cfg, "OVERLAY");
   al_save_config_file("pm.cfg", cfg);
   al_destroy_config(cfg);
}

void mwConfig::merge_config(const char* merge_config_file)
{
   // load base_config
   ALLEGRO_CONFIG * base_config = al_load_config_file("pm.cfg");
   if (!base_config)
   {
      printf("error loading pm.cfg");
      mMain.fast_exit(0);
   }

   // load merge_config
   ALLEGRO_CONFIG * merge_config = al_load_config_file(merge_config_file);
   if (!merge_config)
   {
      printf("error loading %s\n", merge_config_file);
      al_destroy_config(base_config);
      mMain.fast_exit(0);
   }

   // merge merge_config into base_config
   al_merge_config_into(base_config, merge_config);

   // save base_config
   al_save_config_file("pm.cfg", base_config);

   al_destroy_config(base_config);
   al_destroy_config(merge_config);
}


void mwConfig::save_config(int type)
{
   //printf("mwConfig::save_config(%d)\n", type);

   char msg[1024];
   ALLEGRO_CONFIG * cfg = al_load_config_file("pm.cfg");
   if(!cfg)
   {
      sprintf(msg, "error opening pm.cfg to save");
      mInput.m_err(msg);
      printf("%s\n", msg);
      return;
   }

   // only save if specifically requested, then quit
   if (type == PM_CFG_SAVE_SPEED)
   {
      asci(GAME, mLoop.frame_speed)
      al_save_config_file("pm.cfg", cfg);
      al_destroy_config(cfg);
      return;
   }


   if ((type == 0) || (type == PM_CFG_SAVE_DISPLAY))
   {
      asci(SCREEN, mDisplay.disp_x_wind)
      asci(SCREEN, mDisplay.disp_y_wind)
      asci(SCREEN, mDisplay.disp_w_wind)
      asci(SCREEN, mDisplay.disp_h_wind)
      ascf(SCREEN, mDisplay.scale_factor)
      asci(SCREEN, mDisplay.fullscreen)
      asci(SCREEN, mDisplay.fullscreen_monitor_num)
      asci(SCREEN, mLogo.show_splash_screen)
      asci(SCREEN, mDisplay.saved_display_transform_double)
      asci(SCREEN, mDisplay.display_transform_double_max)
   }

   // only save if specifically requested, not with all
   if (type == PM_CFG_SAVE_LOCAL_PLAYER_COLOR)
   {
      asci(GAME, mLevel.mPlayer.syn[0].color)
   }
   if (type == PM_CFG_SAVE_OVERWORLD_GATE_LAST_TOUCHED)
   {
      asci(GAME, mLevel.mPlayer.syn[0].overworld_last_touched_gate_level)
   }

   if ((type == 0) || (type == PM_CFG_SAVE_START_LEVEL))
   {
      asci(GAME, mLevel.start_level)
   }

   asci(GAME, mLevel.mPlayer.loc[0].name_display)
   asci(GAME, mMain.classic_mode)
   asci(GAME, mGameState.transition_speed)
   asci(GAME, mScreen.viewport_mode)
   asci(GAME, mScreen.viewport_show_hyst)
   ascf(GAME, mScreen.viewport_x_div)
   ascf(GAME, mScreen.viewport_y_div)
   asci(GAME, mScreen.viewport_look_player_motion)
   asci(GAME, mScreen.viewport_look_up_down)
   asci(GAME, mScreen.viewport_look_player_facing_left_right)
   asci(GAME, mScreen.viewport_look_rocket)
   asci(GAME, mLoop.speed_control_lock)
   asci(GAME, mLoop.frame_speed)
   asci(GAME, mLoop.reset_frame_speed_at_program_start)
   asci(GAME, mLoop.eco_draw)



   if ((type == 0) || (type == PM_CFG_SAVE_SHOT_CONFIG))
   {
      asci(GAME, mGameState.player_vs_player_shots)
      asci(GAME, mGameState.player_vs_player_shot_damage)
      asci(GAME, mGameState.player_vs_self_shots)
   }



   asci(GAMECONTROLS, mLevel.mPlayer.loc[0].up_key)
   asci(GAMECONTROLS, mLevel.mPlayer.loc[0].down_key)
   asci(GAMECONTROLS, mLevel.mPlayer.loc[0].left_key)
   asci(GAMECONTROLS, mLevel.mPlayer.loc[0].right_key)
   asci(GAMECONTROLS, mLevel.mPlayer.loc[0].jump_key)
   asci(GAMECONTROLS, mLevel.mPlayer.loc[0].fire_key)
   asci(GAMECONTROLS, mLevel.mPlayer.loc[0].menu_key)

   asci(FUNCTIONKEYS, mInput.function_key_fullscreen)
   asci(FUNCTIONKEYS, mInput.function_key_text_double)
   asci(FUNCTIONKEYS, mInput.function_key_debug_overlay)
   asci(FUNCTIONKEYS, mInput.function_key_zoom_in)
   asci(FUNCTIONKEYS, mInput.function_key_zoom_out)
   asci(FUNCTIONKEYS, mInput.function_key_printscreen)
   asci(FUNCTIONKEYS, mInput.function_key_fakekey)
   asci(FUNCTIONKEYS, mInput.function_key_force_save)
   asci(FUNCTIONKEYS, mInput.function_key_init_background)
   asci(FUNCTIONKEYS, mInput.function_key_speed_dec)
   asci(FUNCTIONKEYS, mInput.function_key_speed_inc)

   asci(FUNCTIONKEYS, mInput.enable_dev_keyboard_shortcuts)



   if ((type == 0) || (type == PM_CFG_SAVE_DISPLAY))
   {
      asci(SOUND, mSound.sound_on)
      asci(SOUND, mSound.se_scaler)
      asci(SOUND, mSound.st_scaler)
   }

   if ((type == 0) || (type == PM_CFG_SAVE_SERVER_ADDRESS))
   {
      al_set_config_value(cfg, "NETWORK", "server_IP", mNetgame.server_address);
   }

   if (type == PM_CFG_SAVE_PLAYER_NAME)
   {
      al_set_config_value(cfg, "NETWORK", "player_name", mLevel.mPlayer.syn[0].name);
   }


   if ((type == 0) || (type == PM_CFG_SAVE_NETGAME_CLIENT_CHASE_OFFSET))
   {
      ascf(NETWORK, mNetgame.client_chase_offset)
   }

   asci(NETWORK, mNetgame.server_port)
   ascf(NETWORK, mNetgame.client_chase_offset_auto_offset)
   asci(NETWORK, mNetgame.client_chase_offset_mode)




   asci(LOGGING, mLog.autosave_log_on_level_done)
   asci(LOGGING, mLog.autosave_log_on_level_quit)
   asci(LOGGING, mLog.autosave_log_on_program_exit)

   asci(LOGGING, mLog.log_types[LOG_error].action)
   asci(LOGGING, mLog.log_types[LOG_NET].action)
   asci(LOGGING, mLog.log_types[LOG_NET_DIF_REWIND].action)
   asci(LOGGING, mLog.log_types[LOG_NET_DIF_CREATE].action)
   asci(LOGGING, mLog.log_types[LOG_NET_DIF_TRX].action)
   asci(LOGGING, mLog.log_types[LOG_NET_DIF_TRX_PACKET].action)
   asci(LOGGING, mLog.log_types[LOG_NET_DIF_APPLY].action)
   asci(LOGGING, mLog.log_types[LOG_NET_DIF_ACK].action)
   asci(LOGGING, mLog.log_types[LOG_NET_CDAT].action)
   asci(LOGGING, mLog.log_types[LOG_NET_TIMER_ADJUST].action)
   asci(LOGGING, mLog.log_types[LOG_NET_CLIENT_PING].action)
   asci(LOGGING, mLog.log_types[LOG_NET_FILE_TRANSFER].action)
   asci(LOGGING, mLog.log_types[LOG_NET_ENDING_STATS].action)
   asci(LOGGING, mLog.log_types[LOG_NET_BANDWIDTH].action)
   asci(LOGGING, mLog.log_types[LOG_NET_SESSION].action)
   asci(LOGGING, mLog.log_types[LOG_OTH_PROGRAM_STATE].action)
   asci(LOGGING, mLog.log_types[LOG_OTH_TRANSITIONS].action)
   asci(LOGGING, mLog.log_types[LOG_OTH_LEVEL_DONE].action)
   asci(LOGGING, mLog.log_types[LOG_TMR].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_cpu].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_rebuild_bitmaps].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_move_tot].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_move_all].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_move_enem].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_draw_tot].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_draw_all].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_draw_gate].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_bmsg_add].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_bmsg_draw].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_scrn_overlay].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_sdif].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_cdif].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_rwnd].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_client_timer_adj].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_client_ping].action)
   asci(LOGGING, mLog.log_types[LOG_TMR_proc_rx_buffer].action)


   asci(DEMO, mDemoMode.config_autoplay_enabled)
   asci(DEMO, mGameMoves.autosave_game_on_level_done)
   asci(DEMO, mGameMoves.autosave_game_on_level_quit)
   asci(DEMO, mGameMoves.server_send_files_to_clients)
   ascf(DEMO, mDemoMode.overlay_opacity)
   asci(DEMO, mDemoMode.debug_complete_level_by_pressing_fire_on_gate)
   asci(DEMO, mScreen.demo_controls_mode)
   asci(DEMO, mScreen.demo_controls_small_text)
   asci(DEMO, mScreen.demo_controls_tray_mode)
   asci(DEMO, mScreen.demo_controls_overlay_x)
   asci(DEMO, mScreen.demo_controls_overlay_y)

   asci(LEVEL_STATS, mLevel.level_stats_show_level_number)

   asci(LEVEL_EDITOR, mLevel.make_backup_on_save_level);
   asci(LEVEL_EDITOR, mBitmapTools.make_backup_on_save_bitmap);
   asci(LEVEL_EDITOR, mEditorMain.level_editor_quit_confirmation_dialog);
   asci(LEVEL_EDITOR, mLoop.autosave_level_editor_state);


   asci(BMSG, mBottomMessage.display_enable)
   asci(BMSG, mBottomMessage.display_timer_reset_val)
   asci(BMSG, mBottomMessage.num_lines)
   ascf(BMSG, mBottomMessage.io)
   ascf(BMSG, mBottomMessage.fo)
   ascf(BMSG, mBottomMessage.ihs)
   ascf(BMSG, mBottomMessage.ivs)
   ascf(BMSG, mBottomMessage.fhs)
   ascf(BMSG, mBottomMessage.fvs)
   asci(BMSG, mBottomMessage.disp_player)
   asci(BMSG, mBottomMessage.disp_enemy)
   asci(BMSG, mBottomMessage.disp_item)
   asci(BMSG, mBottomMessage.disp_health)
   asci(BMSG, mBottomMessage.disp_player_text_long)

   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_JOIN])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_QUIT])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_DIED])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_SHOW_DAMAGE])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_KEY])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_SWITCH])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_DOOR])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_LOCKED_EXIT])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_BOMB])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_ROCKET])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_COIN])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_BONUS])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_HURT_BY_PLAYER])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_HURT_BY_ENEMY])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_KILLED_ENEMY])
   asci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_SHOT_ENEMY])

   asci(SETTINGS, mSettings.current_page)
   asci(SETTINGS, mSettings.show_advanced)
   asci(SETTINGS, mSettings.show_debug)
   asci(SETTINGS, mSettings.log_group)


   asci(OVERLAY, mSettings.number_of_debug_overlay_modes);
   asci(OVERLAY, mSettings.overlay_grid[0][0])
   asci(OVERLAY, mSettings.overlay_grid[1][0])
   asci(OVERLAY, mSettings.overlay_grid[2][0])
   asci(OVERLAY, mSettings.overlay_grid[3][0])
   asci(OVERLAY, mSettings.overlay_grid[4][0])
   asci(OVERLAY, mSettings.overlay_grid[5][0])
   asci(OVERLAY, mSettings.overlay_grid[6][0])
   asci(OVERLAY, mSettings.overlay_grid[7][0])
   asci(OVERLAY, mSettings.overlay_grid[8][0])
   asci(OVERLAY, mSettings.overlay_grid[9][0])
   asci(OVERLAY, mSettings.overlay_grid[0][1])
   asci(OVERLAY, mSettings.overlay_grid[1][1])
   asci(OVERLAY, mSettings.overlay_grid[2][1])
   asci(OVERLAY, mSettings.overlay_grid[3][1])
   asci(OVERLAY, mSettings.overlay_grid[4][1])
   asci(OVERLAY, mSettings.overlay_grid[5][1])
   asci(OVERLAY, mSettings.overlay_grid[6][1])
   asci(OVERLAY, mSettings.overlay_grid[7][1])
   asci(OVERLAY, mSettings.overlay_grid[8][1])
   asci(OVERLAY, mSettings.overlay_grid[9][1])
   asci(OVERLAY, mSettings.overlay_grid[0][2])
   asci(OVERLAY, mSettings.overlay_grid[1][2])
   asci(OVERLAY, mSettings.overlay_grid[2][2])
   asci(OVERLAY, mSettings.overlay_grid[3][2])
   asci(OVERLAY, mSettings.overlay_grid[4][2])
   asci(OVERLAY, mSettings.overlay_grid[5][2])
   asci(OVERLAY, mSettings.overlay_grid[6][2])
   asci(OVERLAY, mSettings.overlay_grid[7][2])
   asci(OVERLAY, mSettings.overlay_grid[8][2])
   asci(OVERLAY, mSettings.overlay_grid[9][2])
   asci(OVERLAY, mSettings.overlay_grid[0][3])
   asci(OVERLAY, mSettings.overlay_grid[1][3])
   asci(OVERLAY, mSettings.overlay_grid[2][3])
   asci(OVERLAY, mSettings.overlay_grid[3][3])
   asci(OVERLAY, mSettings.overlay_grid[4][3])
   asci(OVERLAY, mSettings.overlay_grid[5][3])
   asci(OVERLAY, mSettings.overlay_grid[6][3])
   asci(OVERLAY, mSettings.overlay_grid[7][3])
   asci(OVERLAY, mSettings.overlay_grid[8][3])
   asci(OVERLAY, mSettings.overlay_grid[9][3])

   al_save_config_file("pm.cfg", cfg);
   al_destroy_config(cfg);

}

void mwConfig::load_config(int type)
{
   // this reads values and supplies default values if unable to read
   // after that, it immediately calls save_config in case values were not found and defaults were used

   //printf("mwConfig::load_config(%d)\n", type);

   char msg[1024];
   ALLEGRO_CONFIG * cfg = NULL;

   int recreate = 0;
   cfg = al_load_config_file("pm.cfg");
   if (!cfg)
   {
      recreate = 1;
      sprintf(msg, "error loading pm.cfg -- recreating");
      printf("%s\n", msg);

      create_config();

      // try to load again after creating
      cfg = al_load_config_file("pm.cfg");
      if (!cfg)
      {
         sprintf(msg, "error creating pm.cfg -- aborting");
         printf("%s\n", msg);
         return;
      }
   }

   const char* val;

   // get player color and name first
   val = al_get_config_value(cfg, "NETWORK", "player_name");
   if (!val) sprintf(mLevel.mPlayer.syn[0].name, "default");
   else snprintf(mLevel.mPlayer.syn[0].name, 9, "%s", val);

   agci(GAME, mLevel.mPlayer.syn[0].color, 8)

   // if set, this is the only thing we will load
   if (type == PM_CFG_LOAD_PLAYER_NAME_AND_COLOR) return;


   agci(SCREEN, mDisplay.disp_x_wind, 200)
   agci(SCREEN, mDisplay.disp_y_wind, 40)
   agci(SCREEN, mDisplay.disp_w_wind, 1280)
   agci(SCREEN, mDisplay.disp_h_wind, 1024)
   agci(SCREEN, mDisplay.fullscreen, 1)
   agci(SCREEN, mDisplay.fullscreen_monitor_num, 0)
   agci(SCREEN, mLogo.show_splash_screen, 1)
   agci(SCREEN, mDisplay.display_transform_double_max, 3)
   agci(SCREEN, mDisplay.saved_display_transform_double, 0)

   agcf(SCREEN, mDisplay.scale_factor, 1.0)
   //mDisplay.set_scale_factor(1.0, 1); // reset to 1.0 with every program start
   mDisplay.set_scale_factor(mDisplay.scale_factor, 1);

   agci(SCREEN, mLogo.show_splash_screen, 1)
   if (!mLogo.show_splash_screen) mLogo.splash_screen_done = 1;

   agci(GAME, mLevel.mPlayer.loc[0].name_display, 1)
   agci(GAME, mLevel.start_level, 1)
   agci(GAME, mLevel.mPlayer.syn[0].overworld_last_touched_gate_level, 0)
   agci(GAME, mMain.classic_mode, 0)
   agci(GAME, mGameState.transition_speed, 2)
   agci(GAME, mScreen.viewport_mode, 1)
   agci(GAME, mScreen.viewport_show_hyst, 0)
   agcf(GAME, mScreen.viewport_x_div, 0.33)
   agcf(GAME, mScreen.viewport_y_div, 0.33)
   agci(GAME, mScreen.viewport_look_player_motion, 0)
   agci(GAME, mScreen.viewport_look_up_down, 1)
   agci(GAME, mScreen.viewport_look_player_facing_left_right, 0)
   agci(GAME, mScreen.viewport_look_rocket, 1)
   agci(GAME, mLoop.speed_control_lock, 1)
   agci(GAME, mLoop.reset_frame_speed_at_program_start, 1)
   agci(GAME, mGameState.player_vs_player_shots, 1)
   agci(GAME, mGameState.player_vs_player_shot_damage, 5)
   agci(GAME, mGameState.player_vs_self_shots, 1)

   agci(GAME, mLoop.eco_draw, 0)

   if (mLoop.reset_frame_speed_at_program_start) mLoop.frame_speed = 40;
   else
   {
      agci(GAME, mLoop.frame_speed, 40)
   }

   agci(GAMECONTROLS, mLevel.mPlayer.loc[0].up_key,    ALLEGRO_KEY_UP)
   agci(GAMECONTROLS, mLevel.mPlayer.loc[0].down_key,  ALLEGRO_KEY_DOWN)
   agci(GAMECONTROLS, mLevel.mPlayer.loc[0].left_key,  ALLEGRO_KEY_LEFT)
   agci(GAMECONTROLS, mLevel.mPlayer.loc[0].right_key, ALLEGRO_KEY_RIGHT)
   agci(GAMECONTROLS, mLevel.mPlayer.loc[0].jump_key,  ALLEGRO_KEY_SPACE)
   agci(GAMECONTROLS, mLevel.mPlayer.loc[0].fire_key,  ALLEGRO_KEY_ALT)
   agci(GAMECONTROLS, mLevel.mPlayer.loc[0].menu_key,  ALLEGRO_KEY_ESCAPE)

   agci(FUNCTIONKEYS, mInput.function_key_zoom_out,        ALLEGRO_KEY_F5)
   agci(FUNCTIONKEYS, mInput.function_key_zoom_in,         ALLEGRO_KEY_F6)
   agci(FUNCTIONKEYS, mInput.function_key_debug_overlay,   ALLEGRO_KEY_F10)
   agci(FUNCTIONKEYS, mInput.function_key_text_double,     ALLEGRO_KEY_F11)
   agci(FUNCTIONKEYS, mInput.function_key_fullscreen,      ALLEGRO_KEY_F12)
   agci(FUNCTIONKEYS, mInput.function_key_printscreen,     0)
   agci(FUNCTIONKEYS, mInput.function_key_fakekey,         0)
   agci(FUNCTIONKEYS, mInput.function_key_force_save,      0)
   agci(FUNCTIONKEYS, mInput.function_key_init_background, 0)
   agci(FUNCTIONKEYS, mInput.function_key_speed_dec,       ALLEGRO_KEY_F7)
   agci(FUNCTIONKEYS, mInput.function_key_speed_inc,       ALLEGRO_KEY_F8)

   agci(FUNCTIONKEYS, mInput.enable_dev_keyboard_shortcuts, 0)


   agci(SOUND, mSound.sound_on, 1)
   agci(SOUND, mSound.se_scaler, 3)
   agci(SOUND, mSound.st_scaler, 1)

   agci(LEVEL_EDITOR, mLoop.autosave_level_editor_state, 0)
   agci(LEVEL_EDITOR, mLevel.make_backup_on_save_level, 0)
   agci(LEVEL_EDITOR, mBitmapTools.make_backup_on_save_bitmap, 0)
   agci(LEVEL_EDITOR, mEditorMain.level_editor_quit_confirmation_dialog, 1)

   agci(SETTINGS, mSettings.current_page, 0)
   agci(SETTINGS, mSettings.show_advanced, 0)
   agci(SETTINGS, mSettings.show_debug, 0)
   agci(SETTINGS, mSettings.log_group, 1)


   val = al_get_config_value(cfg, "NETWORK", "server_IP");
   if (!val) sprintf(mNetgame.server_address, "purplemartians.org");
   else sprintf(mNetgame.server_address, "%s", val);

   agci(NETWORK, mNetgame.server_port, 24785)
   agcf(NETWORK, mNetgame.client_chase_offset, 0.02)
   agcf(NETWORK, mNetgame.client_chase_offset_auto_offset, 0.005)
   agci(NETWORK, mNetgame.client_chase_offset_mode, 1)

   agci(LOGGING, mLog.autosave_log_on_level_done, 0)
   agci(LOGGING, mLog.autosave_log_on_level_quit, 0)
   agci(LOGGING, mLog.autosave_log_on_program_exit, 0)
   agci(LOGGING, mLog.log_types[LOG_error].action, 3)
   agci(LOGGING, mLog.log_types[LOG_NET].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_DIF_REWIND].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_DIF_CREATE].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_DIF_TRX].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_DIF_TRX_PACKET].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_DIF_APPLY].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_DIF_ACK].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_CDAT].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_TIMER_ADJUST].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_CLIENT_PING].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_FILE_TRANSFER].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_ENDING_STATS].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_BANDWIDTH].action, 0)
   agci(LOGGING, mLog.log_types[LOG_NET_SESSION].action, 0)
   agci(LOGGING, mLog.log_types[LOG_OTH_PROGRAM_STATE].action, 0)
   agci(LOGGING, mLog.log_types[LOG_OTH_TRANSITIONS].action, 0)
   agci(LOGGING, mLog.log_types[LOG_OTH_LEVEL_DONE].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_cpu].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_rebuild_bitmaps].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_move_tot].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_move_all].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_move_enem].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_draw_tot].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_draw_all].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_draw_gate].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_bmsg_add].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_bmsg_draw].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_scrn_overlay].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_sdif].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_cdif].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_rwnd].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_client_timer_adj].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_client_ping].action, 0)
   agci(LOGGING, mLog.log_types[LOG_TMR_proc_rx_buffer].action, 0)

   agci(LEVEL_STATS, mLevel.level_stats_show_level_number, 0)

   agci(DEMO, mDemoMode.config_autoplay_enabled, 1)
   agci(DEMO, mGameMoves.autosave_game_on_level_done, 0)
   agci(DEMO, mGameMoves.autosave_game_on_level_quit, 0)
   agci(DEMO, mGameMoves.server_send_files_to_clients, 0)
   agcf(DEMO, mDemoMode.overlay_opacity, 0)
   agci(DEMO, mDemoMode.debug_complete_level_by_pressing_fire_on_gate, 0)
   agci(DEMO, mScreen.demo_controls_small_text, 0)
   agci(DEMO, mScreen.demo_controls_tray_mode, 0)
   agci(DEMO, mScreen.demo_controls_mode, 0)
   agci(DEMO, mScreen.demo_controls_overlay_x, -1)
   agci(DEMO, mScreen.demo_controls_overlay_y, -1)

   agci(BMSG, mBottomMessage.display_enable, 1)
   agci(BMSG, mBottomMessage.display_timer_reset_val, 3)
   agci(BMSG, mBottomMessage.num_lines, 8)
   agcf(BMSG, mBottomMessage.io, 1.0)
   agcf(BMSG, mBottomMessage.fo, 0.1)
   agcf(BMSG, mBottomMessage.ihs, 0.5)
   agcf(BMSG, mBottomMessage.ivs, 0.5)
   agcf(BMSG, mBottomMessage.fhs, 0.1)
   agcf(BMSG, mBottomMessage.fvs, 0.1)
   agci(BMSG, mBottomMessage.disp_player, 0)
   agci(BMSG, mBottomMessage.disp_enemy, 0)
   agci(BMSG, mBottomMessage.disp_item, 0)
   agci(BMSG, mBottomMessage.disp_health, 0)
   agci(BMSG, mBottomMessage.disp_player_text_long, 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_JOIN], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_QUIT], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_DIED], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_SHOW_DAMAGE], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_KEY], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_SWITCH], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_DOOR], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_LOCKED_EXIT], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_BOMB], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_ROCKET], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_COIN], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_BONUS], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_HURT_BY_PLAYER], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_HURT_BY_ENEMY], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_KILLED_ENEMY], 1)
   agci(BMSG, mBottomMessage.filter_event[PM_GAME_EVENT_PLAYER_SHOT_ENEMY], 1)

   agci(OVERLAY, mSettings.number_of_debug_overlay_modes, 2)
   agci(OVERLAY, mSettings.overlay_grid[0][0], 0)
   agci(OVERLAY, mSettings.overlay_grid[1][0], 0)
   agci(OVERLAY, mSettings.overlay_grid[2][0], 0)
   agci(OVERLAY, mSettings.overlay_grid[3][0], 0)
   agci(OVERLAY, mSettings.overlay_grid[4][0], 0)
   agci(OVERLAY, mSettings.overlay_grid[5][0], 0)
   agci(OVERLAY, mSettings.overlay_grid[6][0], 0)
   agci(OVERLAY, mSettings.overlay_grid[7][0], 0)
   agci(OVERLAY, mSettings.overlay_grid[8][0], 0)
   agci(OVERLAY, mSettings.overlay_grid[9][0], 0)
   agci(OVERLAY, mSettings.overlay_grid[0][1], 1)
   agci(OVERLAY, mSettings.overlay_grid[1][1], 0)
   agci(OVERLAY, mSettings.overlay_grid[2][1], 0)
   agci(OVERLAY, mSettings.overlay_grid[3][1], 0)
   agci(OVERLAY, mSettings.overlay_grid[4][1], 0)
   agci(OVERLAY, mSettings.overlay_grid[5][1], 0)
   agci(OVERLAY, mSettings.overlay_grid[6][1], 0)
   agci(OVERLAY, mSettings.overlay_grid[7][1], 0)
   agci(OVERLAY, mSettings.overlay_grid[8][1], 0)
   agci(OVERLAY, mSettings.overlay_grid[9][1], 0)
   agci(OVERLAY, mSettings.overlay_grid[0][2], 0)
   agci(OVERLAY, mSettings.overlay_grid[1][2], 0)
   agci(OVERLAY, mSettings.overlay_grid[2][2], 0)
   agci(OVERLAY, mSettings.overlay_grid[3][2], 0)
   agci(OVERLAY, mSettings.overlay_grid[4][2], 0)
   agci(OVERLAY, mSettings.overlay_grid[5][2], 0)
   agci(OVERLAY, mSettings.overlay_grid[6][2], 0)
   agci(OVERLAY, mSettings.overlay_grid[7][2], 0)
   agci(OVERLAY, mSettings.overlay_grid[8][2], 0)
   agci(OVERLAY, mSettings.overlay_grid[9][2], 0)
   agci(OVERLAY, mSettings.overlay_grid[0][3], 0)
   agci(OVERLAY, mSettings.overlay_grid[1][3], 0)
   agci(OVERLAY, mSettings.overlay_grid[2][3], 0)
   agci(OVERLAY, mSettings.overlay_grid[3][3], 0)
   agci(OVERLAY, mSettings.overlay_grid[4][3], 0)
   agci(OVERLAY, mSettings.overlay_grid[5][3], 0)
   agci(OVERLAY, mSettings.overlay_grid[6][3], 0)
   agci(OVERLAY, mSettings.overlay_grid[7][3], 0)
   agci(OVERLAY, mSettings.overlay_grid[8][3], 0)
   agci(OVERLAY, mSettings.overlay_grid[9][3], 0)

   al_destroy_config(cfg);

   save_config(); // to save default values

   if (recreate)
   {
      // these are not saved with save_config(0);
      save_config(PM_CFG_SAVE_LOCAL_PLAYER_COLOR);
      save_config(PM_CFG_SAVE_OVERWORLD_GATE_LAST_TOUCHED);
   }
}
