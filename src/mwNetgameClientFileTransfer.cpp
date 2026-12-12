// mwNetgameClientFileTransfer.cpp

#include "pm.h"
#include "mwNetgame.h"
#include "mwPacketBuffer.h"
#include "mwLog.h"
#include "mwLoop.h"
#include "mwGameMoves.h"



void mwNetgame::client_send_crfl()
{
   mLog.add(LOG_NET_FILE_TRANSFER, 6, -1, 0,0,0,0,0,0,0,0,0,0, "tx clrf - client request file");
   char data[PACKET_BUFFER_SIZE] = {0}; int pos;
   mPacketBuffer.PacketName(data, pos, "crfl");
   clientSend(data, pos);
}

void mwNetgame::client_proc_srrf_packet(int i)
{
   int val = mPacketBuffer.PacketGetInt32(i);
   char msg[256];
   //   mLog.log_add_prefixed_textf(LOG_NET_FILE_TRANSFER, -1, "rx srrf - %s\n", mGameMoves.get_save_txt(val, msg)) ;
   //   mLog.add(LOG_NET_FILE_TRANSFER, 4, 0,0,0,0,0,0,0,0,0, "rx srrf - ", mGameMoves.get_save_txt(val, msg)) ;

   mLog.add(LOG_NET_FILE_TRANSFER, 4, -1, 0,0,0,0,0,0,0,0,0,0, mGameMoves.get_save_txt(val, msg));

   // if blocking in CLIENT_PREEXIT2 state, advance to next state
   if ((val) && (mLoop.state[1] == PM_PROGRAM_STATE_CLIENT_PREEXIT2)) mLoop.state[0] = PM_PROGRAM_STATE_CLIENT_EXIT;
}



void mwNetgame::client_proc_sfil_packet(int i)
{
   int seq     = mPacketBuffer.PacketGetInt32(i);
   int max_seq = mPacketBuffer.PacketGetInt32(i);
   int sb      = mPacketBuffer.PacketGetInt32(i);
   int sz      = mPacketBuffer.PacketGetInt32(i);
   int id      = mPacketBuffer.PacketGetInt32(i);
   int fsize   = mPacketBuffer.PacketGetInt32(i); // uncompressed file size

   //printf("rx sfil piece [%d of %d] id:[%d] st:%4d sz:%4d fsz:%4d\n", seq+1, max_seq, id, sb, sz, fsize);

   memcpy(client_sfil_buffer + sb, mPacketBuffer.rx_buf[i].data+28, sz);    // put the piece of data in the buffer
   client_sfil_buffer_pieces[seq] = id;                                     // mark it with id

   int complete = 1;                                         // did we just get the last piece? (yes by default)
   for (int i=0; i< max_seq; i++)
      if (client_sfil_buffer_pieces[i] != id) complete = 0;  // no, if any piece does not have latest id

   if (complete)
   {
      // uncompress
      //char dmp[fsize + 128];
      char dmp[200128];


      uLongf destLen = sizeof(dmp);
      uncompress((Bytef*)dmp, (uLongf*)&destLen, (Bytef*)client_sfil_buffer, sizeof(client_sfil_buffer));

      // copy to variables
      char fname[256];
      memcpy(fname, dmp, sizeof(fname));

      char msg[1024];
      sprintf(msg, "rx %s size:[%d] id:[%d]", fname, fsize, id);
      mLog.add(LOG_NET_FILE_TRANSFER, 5, -1, 0,0,0,0,0,0,0,0,0,0, msg);

      // write to file
      FILE *fp = fopen(fname, "wb");
      if (!fp)
      {
         printf("Error opening %s", fname);
         return;
      }
      fwrite(dmp + 128, fsize, 1, fp);
      fclose(fp);

      client_send_sfak_packet(id); // send ack

      if (mLoop.state[1] == PM_PROGRAM_STATE_CLIENT_PREEXIT2) mLoop.state[0] = PM_PROGRAM_STATE_CLIENT_EXIT;
   }
}



void mwNetgame::client_send_sfak_packet(int id)
{
   // printf("Client ack id:%d\n", id);
   char data[PACKET_BUFFER_SIZE] = {0}; int pos;
   mPacketBuffer.PacketName(data, pos, "sfak");
   mPacketBuffer.PacketPutInt32(data, pos, id);
   clientSend(data, pos);
}

