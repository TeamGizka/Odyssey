#include "../include/netlayerinternal.h"
#include "../include/exonet.h"

const unsigned long CNetLayer::SEND_COMPRESSED_DATA = 1;
const unsigned long CNetLayer::SEND_FLUSH_CACHE = 2;
const unsigned long CNetLayer::SEND_LOW_PRIORITY = 4;
const unsigned long CNetLayer::SEND_COMPRESSED_BY_NETLAYER = 16;
const unsigned long CNetLayer::SEND_SINGLE_RECIPIENT = 32;
const unsigned long CNetLayer::PLAYERID_ALL_CLIENTS = 0xFFFFFFFF;
const unsigned long CNetLayer::PLAYERID_INVALIDID = 0xFFFFFFFE;
const unsigned long CNetLayer::PLAYERID_SERVER = 0xFFFFFFFD;
const unsigned long CNetLayer::PLAYERID_ALL_PLAYERS = 0xFFFFFFF7;
const unsigned long CNetLayer::APPLICATION_CLIENT = 0x400000;
const unsigned long CNetLayer::APPLICATION_SERVER = 0x800000;
const unsigned long CNetLayer::COMPRESS_BUFFERSIZE = NETLAYER_COMPRESS_BUFFER_SIZE;
const unsigned long CNetLayer::MESSAGE_MINIMUM_COMPRESS_SIZE = 128;
const int CNetLayer::MESSAGE_COMPRESSION_LEVEL = NETLAYER_COMPRESSION_LEVEL;
const unsigned long CNetLayer::ENUM_SESSIONS_INTERVAL = 3000;
const unsigned long CNetLayer::ENUM_SESSIONS_LIST_INTERVAL = 10000;
const unsigned long CNetLayer::PURGE_CONNECTIONS_INTERVAL = 30000;
const unsigned long CNetLayer::CONNECTION_PENDING = 2;
const unsigned long CNetLayer::SLIDING_WINDOW_INVALIDID = 0xFFFFFFFF;
const unsigned long CNetLayer::TIME_PURGE_ADDRESSES = 30;

const unsigned long CNetLayer::PROTOCOL_UDP = CExoNet::PROTOCOL_UDP;
const unsigned long CNetLayer::PROTOCOL_ADDRTRANSLATE = CExoNet::PROTOCOL_ADDRTRANSLATE;
const unsigned long CNetLayer::INSTANCE_CLIENT = CExoNet::INSTANCE_CLIENT;
const unsigned long CNetLayer::INSTANCE_SERVER = CExoNet::INSTANCE_SERVER;
