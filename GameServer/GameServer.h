#include "NetUtil.h"
#include "GameLoop.h"

#pragma comment(lib, "ws2_32.lib")

struct CClientSession
{
    bool used = false;
    bool ready = false;
    bool left = false;
    SOCKET sock = INVALID_SOCKET;
    HANDLE thread;
    CRITICAL_SECTION sendLock;



};

struct InputSlot
{
    bool active = false;
    uint32_t lastSequence = 0;
    CS_Input input = {};
    sockaddr_in addr = {};
    bool hasAddr = false;
};

class CGameServer
{
public:
    ~CGameServer();

    bool Start();

    void AcceptLoop();
    static DWORD WINAPI TcpCommThread(LPVOID param);   
    void TcpCommLoop(SOCKET sock);

    uint8_t TryRegisterSeat(SOCKET sock, ERejectReason& outReason); 
    bool SendPacket(CClientSession& s, const char* data, int len); 

    void SendConnectResult(SOCKET sock, uint8_t playerId, ERejectReason reason);

    static DWORD WINAPI UdpRecvThread(LPVOID param);
    void UdpRecvLoop();

    void CopyInputs(CS_Input outInputs[MAX_PLAYERS]);
    void CopyUdpAddrs(sockaddr_in outAddrs[MAX_PLAYERS], bool outHasAddr[MAX_PLAYERS]);
    void SendToAll(const char* data, int len);

    void GetParticipants(bool outJoined[MAX_PLAYERS]);

    bool TryStartGame();
    SOCKET GetUdpSocket() const { return m_udpSock; }

    void ClearInputs();

    void SetReady(uint8_t playerId);
    void SendLobbyStateToAll();

    HANDLE GetStartEvent() const { return m_startEvent; }

    void ResetLobby();

    void ReleaseSeat(uint8_t playerId);
    void GetLeftPlayers(bool outLeft[MAX_PLAYERS]);

private:
    SOCKET m_listenSock = INVALID_SOCKET;
    SOCKET m_udpSock = INVALID_SOCKET;

    CClientSession m_seats[MAX_PLAYERS];
    bool m_inGame = false;
    CRITICAL_SECTION m_seatLock;

    InputSlot m_inputs[MAX_PLAYERS];
    CRITICAL_SECTION m_inputLock;
    HANDLE m_udpRecvThread = NULL;

    CGameLoop m_gameLoop{ this };
    HANDLE m_gameLoopThread = NULL;

    HANDLE m_startEvent = NULL;

};
