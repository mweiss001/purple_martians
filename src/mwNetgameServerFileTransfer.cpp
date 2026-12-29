// mwNetgameServerFileTransfer.cpp

#include "pm.h"
#include "mwNetgame.h"
#include "mwPacketBuffer.h"
#include "mwGameMoves.h"
#include "mwLevel.h"
#include "mwLog.h"


void mwNetgame::server_send_file(int i)
{
   // does the file exist?
   ALLEGRO_FS_ENTRY *FS_fname = al_create_fs_entry(files_to_send[i].name);
   if (!al_fs_entry_exists(FS_fname))
   {
      printf("%s does not exist\n", al_get_fs_entry_name(FS_fname));
      files_to_send[i].active = 0;
      return;
   }

   // the file exists, get filename and size
   files_to_send[i].active = 2;
   char fname[1024];
   sprintf(fname, "%s", files_to_send[i].name);
   int fsize = al_get_fs_entry_size(FS_fname);
   //printf("%s exists -- size:%d \n", fname, fsize);

   // buffer for uncompressed file and filename
   char buf[200000];

   // add filename at the start of the buffer
   sprintf(buf, "%s", fname);

   // read the file into the buffer
   FILE *fp = fopen(fname, "rb");
   if (!fp)
   {
      printf("Error opening %s", fname);
      return;
   }
   fread(buf + 128, sizeof(buf), 1, fp);
   fclose(fp);


   // destination for the compressed data structure
   char dst[200000];

   // compress
   uLongf destLen = sizeof(dst);
   compress((Bytef*)dst, (uLongf*)&destLen, (Bytef*)buf, sizeof(buf));
   int dst_size = destLen;
   //printf("Compressed size:%d\n", dst_size);

   // break into pieces and send
   int num_packets = (dst_size / PACKET_PAYLOAD_CHUNK_SIZE) + 1;

   if (num_packets > 250) printf("File [%s] transfer aborted (more than 250 packets required)\n", fname);
   else
   {
      int start_byte = 0;
      for (int packet_num=0; packet_num < num_packets; packet_num++)
      {
         int packet_data_size = PACKET_PAYLOAD_CHUNK_SIZE; // default size
         if (start_byte + packet_data_size > dst_size) packet_data_size = dst_size - start_byte; // last piece is smaller

         char data[PACKET_BUFFER_SIZE] = {0}; int pos;
         mPacketBuffer.PacketName(data, pos, "sfil");
         mPacketBuffer.PacketPutInt32(data, pos, packet_num);
         mPacketBuffer.PacketPutInt32(data, pos, num_packets);
         mPacketBuffer.PacketPutInt32(data, pos, start_byte);
         mPacketBuffer.PacketPutInt32(data, pos, packet_data_size);
         mPacketBuffer.PacketPutInt32(data, pos, files_to_send[i].id);
         mPacketBuffer.PacketPutInt32(data, pos, fsize); // uncompressed file size

         memcpy(data+pos, dst+start_byte, packet_data_size);
         pos += packet_data_size;

         serverSendTo(data, pos, files_to_send[i].p);

         start_byte+=PACKET_PAYLOAD_CHUNK_SIZE;
      }
   }
}

void mwNetgame::server_proc_sfak_packet(int i)
{
   int p = mLevel.mPlayer.active_local_player; // is this not server? would this not always be 0?
   int id = mPacketBuffer.PacketGetInt32(i);  // client has acknowledged getting this file id
   mLog.add(LOG_NET_FILE_TRANSFER, 8, p, id,0,0,0,0,0,0,0,0,0, "rx sfak - client acknowledged getting file id:");

   for (int i=0; i<20; i++)
      if (files_to_send[i].id == id)
      {
         files_to_send[i].active = 0;
        //printf("filename:%s]\n", files_to_send[i].name);
      }
}

void mwNetgame::server_proc_crfl_packet(int i)
{
   int p = mPacketBuffer.rx_buf[i].p;
   mLog.add(LOG_NET_FILE_TRANSFER, 7, p, 0,0,0,0,0,0,0,0,0,0, "rx clrf - client requested file");
   mGameMoves.save_gm_make_fn("server save on rx crfl packet", p);
}



void mwNetgame::server_add_file_to_send(const char * filename, int p)
{
   // does the file exist?
   ALLEGRO_FS_ENTRY *FS_fname = al_create_fs_entry(filename);
   if (!al_fs_entry_exists(FS_fname))
   {
      mLog.add(LOG_NET_FILE_TRANSFER, 10, p, 0,0,0,0,0,0,0,0,0,0, filename);
      printf("file:%s does not exist\n", filename);
      return;
   }


   // the file exists, get size and test
   int fsize = al_get_fs_entry_size(FS_fname);
   if (fsize > 200000)
   {
      mLog.add(LOG_NET_FILE_TRANSFER, 11, p,fsize,0,0,0,0,0,0,0,0,0, filename);
      printf("file:%s too large %d > 200,000\n", filename, fsize);
      return;
   }

   for (int i=0; i<20; i++)
      if (!files_to_send[i].active)
      {
         files_to_send[i].id = rand(); // random id
         files_to_send[i].active = 1;
         files_to_send[i].attempts = 0;
         files_to_send[i].p = p;
         sprintf(files_to_send[i].name, "%s", filename);
         return;
      }
}

void mwNetgame::server_proc_files_to_send()
{
   // check if file transfer in progress, waiting for acknowledgement
   int in_prog = 0;
   for (int i=0; i<20; i++)
      if (files_to_send[i].active > 1)
      {
         in_prog = 1;
         files_to_send[i].active++;
         //printf("file transfer [%s] -- wait:[%d] attempt[%d]\n", files_to_send[i].name, files_to_send[i].active, files_to_send[i].attempts);
         if (files_to_send[i].active > 9) // waited 10 frames for ack
         {
            if (++files_to_send[i].attempts < 4) server_send_file(i); // resend
            else files_to_send[i].active = 0;                         // abort
         }
      }
   // if no transfer in progress, see if we have one to start
   if (!in_prog)
   {
      for (int i=0; i<20; i++)
         if (files_to_send[i].active == 1)
         {
            mLog.add(LOG_NET_FILE_TRANSFER, 9, -1, 0,0,0,0,0,0,0,0,0,0, "starting file transfer - ", files_to_send[i].name);
            printf("starting file transfer [%s]\n", files_to_send[i].name);
            server_send_file(i);
         }
   }
}

