/**
 * @file main-network-board.cpp
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-12-09
 *
 * @copyright Copyright (c) 2026
 *
 */

#include "main-network-board.hpp"

#include "can-ip-client.hpp"
#include "can-ip-server.hpp"
#include "can-ip.hpp"

#include "fdcan.h"
#include "rng.h"

can_ip::master_stm32 bus_master(&hrng, &hfdcan1, &hfdcan2, &hfdcan3);

#include "rng.h"

#include <cstdint>
#include <stdio.h>

TX_THREAD main_network_board_Thread;
VOID main_network_board(ULONG thread_input);

constexpr uint32_t MNB_APP_STACK_SIZE                  = 256;
constexpr uint32_t MNB_APP_THREAD_PRIO                 = 9;
constexpr uint32_t MNB_APP_THREAD_PREEMPTION_THRESHOLD = MNB_APP_THREAD_PRIO;
constexpr uint32_t MNB_APP_THREAD_TIME_SLICE           = TX_NO_TIME_SLICE;
constexpr uint32_t MNB_APP_THREAD_AUTO_START           = TX_AUTO_START;
constexpr uint32_t MNB_APP_THREAD_DONT_START           = TX_DONT_START;

UINT main_network_board_init(VOID *memory_ptr) {
  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL *)memory_ptr;
  CHAR *pointer;

  if (tx_byte_allocate(byte_pool, (VOID **)&pointer, MNB_APP_STACK_SIZE, TX_NO_WAIT) !=
      TX_SUCCESS) {
    printf("MNB pool allocate error\n");
    return APP_ERROR;
  }

  if (tx_thread_create(
          &main_network_board_Thread,
          (CHAR *)"MNB Thread",
          main_network_board,
          0,
          pointer,
          MNB_APP_STACK_SIZE,
          MNB_APP_THREAD_PRIO,
          MNB_APP_THREAD_PREEMPTION_THRESHOLD,
          MNB_APP_THREAD_TIME_SLICE,
          MNB_APP_THREAD_AUTO_START
      ) != TX_SUCCESS) {
    printf("MNB thread initializing error\n");
    return APP_ERROR;
  }

  // can_ip::node_descriptor_t node = {
  //     .location    = can_ip::node_location_e::CHASSIS,
  //     .detail      = can_ip::node_detail_e::FRONT,
  //     .role        = can_ip::node_role_e::MOTOR,
  //     .instance_id = 1,
  // };

  // can_ip::add_bus(&hfdcan1, can_ip::can_fifo_e::fifo0);
  // can_ip::add_bus(&hfdcan2, can_ip::can_fifo_e::fifo1);
  // can_ip::add_bus(&hfdcan3, can_ip::can_fifo_e::fifo1);
  // can_ip::init(&hrng);

  // server.add_bus(can_ip::present_bus(1));
  // server.add_bus(can_ip::present_bus(2));
  // server.add_bus(can_ip::present_bus(3));
  // server.init();

  // client.init(can_ip::present_bus(1));
  // my_ip = client.get_my_ip();
  // client.create_UDP_socket(my_ip, 11);
  // client.send_socket(my_ip, 11);

  return APP_SUCCESS;
}

void main_network_board(ULONG thread_input) {
  while (1) {
    tx_thread_sleep(1);
  };
}