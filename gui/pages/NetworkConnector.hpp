// pages/NetworkConnector.hpp
#pragma once
#include <SFML/Network.hpp>
#include <nlohmann/json.hpp>
#include <string>
#include <optional>

class NetworkConnector {
public:
  NetworkConnector(std::string server, unsigned port);
  bool   connect();
  int    playerId() const;
  void   sendGet();
  void   sendMove(const std::string& moveStr);
  std::optional<nlohmann::json> receive();  // parst genau ein JSON-Objekt

private:
  sf::TcpSocket        _socket;
  std::string          _buffer;
  int                  _me = -1;
};
