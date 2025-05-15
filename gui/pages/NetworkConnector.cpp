// pages/NetworkConnector.cpp
#include "NetworkConnector.hpp"
using json = nlohmann::json;

NetworkConnector::NetworkConnector(std::string srv, unsigned port)
{
    _socket.connect(srv, port);
    // Handshake: lese "0" oder "1"
    char tmp[32];
    std::size_t received;
    _socket.receive(tmp, sizeof(tmp), received);
    tmp[received] = 0;
    _me = std::atoi(tmp);
}

bool NetworkConnector::connect() {
    return _socket.getRemoteAddress() != sf::IpAddress::None;
}

int NetworkConnector::playerId() const { return _me; }

void NetworkConnector::sendGet() {
    const std::string r = R"("get")";
    _socket.send(r.c_str(), r.size());
}

void NetworkConnector::sendMove(const std::string& m) {
    // m muss z.B. "D7-D6-1" sein
    std::string out = "\"" + m + "\"";
    _socket.send(out.c_str(), out.size());
}

std::optional<json> NetworkConnector::receive() {
    char tmp[4096];
    std::size_t len;
    if (_socket.receive(tmp, sizeof(tmp), len) != sf::Socket::Done)
        return std::nullopt;
    _buffer.append(tmp, len);

    // suche erstes vollständiges '{'…'}'
    int depth = 0;
    size_t start = _buffer.find('{');
    for (size_t i = start; i < _buffer.size(); ++i) {
      if (_buffer[i]=='{') ++depth;
      else if (_buffer[i]=='}') --depth;
      if (depth==0 && start!=std::string::npos) {
        auto piece = _buffer.substr(start, i-start+1);
        _buffer.erase(0, i+1);
        try { return json::parse(piece); }
        catch(...) { return std::nullopt; }
      }
    }
    return std::nullopt;
}
