//  Weather proxy device

#include "zhelpers.h"

int main (void)
{
    void *context = zmq_ctx_new ();

    //  This is where the weather server sits
    void *frontend = zmq_socket (context, ZMQ_XSUB);
    const char *frontend_addr = getenv ("WU_FRONTEND_ENDPOINT");
    if (!frontend_addr)
        frontend_addr = "tcp://127.0.0.1:5556";
    zmq_connect (frontend, frontend_addr);

    //  This is our public endpoint for subscribers
    void *backend = zmq_socket (context, ZMQ_XPUB);
    const char *backend_addr = getenv ("WU_BACKEND_ENDPOINT");
    if (!backend_addr)
        backend_addr = "tcp://*:8100";
    zmq_bind (backend, backend_addr);

    //  Run the proxy until the user interrupts us
    zmq_proxy (frontend, backend, NULL);
    
    zmq_close (frontend);
    zmq_close (backend);
    zmq_ctx_destroy (context);
    return 0;
}
