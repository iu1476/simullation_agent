/* -*- mode: c++ -*- */

#ifndef ipcSocket_h
#define ipcSocket_h

// Begin local includes

#include <QString>
//
// Class definition
//

class ipcSocket
{
public:

    // These static methods are to be called from ipc_initialize() and
    // ipc_finalize(), respectively. These were implemented in
    // ipcSocket.C to ensure that the Winsock initialization is
    // isolated from NuTCRACKER header files.

    static void Initialize();
    static void Finalize();

    // PF_INET, SOCK_STREAM, and TCP are the only supported combination.
    // So, there are no parameters to the constructor.
    ipcSocket();

    // Implement copy semantics.
    ipcSocket(const ipcSocket&);
    ~ipcSocket();
    ipcSocket& operator=(const ipcSocket&);

    // The following methods are for the server side.

    ipcSocket& Bind(int port = 0, int backlog = 1); // Defaults to transient port.
    // ipcSocket& Listen(int backlog = 1);
    ipcSocket Accept(); // Returns a connected socket.

    // The following methods are for the client side.

    // The server address defaults to loopback.
    ipcSocket& Connect(int port, QString address = QString());

    // These methods are used by both client and server.

    ipcSocket& SetDelay(bool); // TCP delay is on by default.
    bool ReadyRead();
    bool ReadForReady(int seconds = 0);
    int Send(const char* buffer, int length);
    int Recv(char* buffer, int length);
    void Close();

    // Wait for connection to close:
    // 0  connection shutdown in both directions
    // 1  timed out
    // 2  unread messages discarded
    // 3  connection reset detected
    int Disconnect();
    // int GetId() const { return my_id; }
#ifdef _WIN32
    unsigned long long GetFD() const;
#else
    int GetFD() const;
#endif
    int GetPort() const;
    // The address has the standard form: d.d.d.d
    QString GetAddress() const;

    void* GetSocket() const { return my_socket; }
    void* GetCTX() const { return my_ctx; }

private:
    void* my_ctx;
    void* my_socket;
    // todo, int my_id;
    // This constructor is used by Accept.
    ipcSocket(void* ctx, void* socket) : my_ctx(ctx), my_socket(socket) {}

    // Support for copy semantics
    void Increment();
    void Decrement();
};

#endif  /*ipc_Socket_h*/