#pragma once
#include <ESP8266WebServer.h>

#include "BoardController.h"

/** HTTP interface: mobile page at "/" and a small JSON API under "/api". */
class WebUI {
 public:
  explicit WebUI(BoardController& controller);
  void begin();
  void handle() { _server.handleClient(); }

 private:
  bool authorised();
  void onRoot();
  void onStatus();
  void onToggle();
  void onNotFound();
  void sendAsset(const char* type, PGM_P data, size_t len, const char* cache);

  BoardController& _controller;
  ESP8266WebServer _server{80};
};
