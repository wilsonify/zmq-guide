//
//  Weather proxy device C++
//
// Olivier Chamoux <olivier.chamoux@fr.thalesgroup.com>
//

#include "zhelpers.hpp"

int main (int argc, char *argv[])
{
    zmq::context_t context(1);

    //  This is where the weather server sits
    zmq::socket_t frontend(context, ZMQ_SUB);
    const char *frontend_addr = getenv("WU_FRONTEND_ENDPOINT");
    if (!frontend_addr)
        frontend_addr = "tcp://127.0.0.1:5556";
    frontend.connect(frontend_addr);

    //  This is our public endpoint for subscribers
    zmq::socket_t backend (context, ZMQ_PUB);
    const char *backend_addr = getenv("WU_BACKEND_ENDPOINT");
    if (!backend_addr)
        backend_addr = "tcp://*:8100";
    backend.bind(backend_addr);

    //  Subscribe on everything
    frontend.setsockopt(ZMQ_SUBSCRIBE, "", 0);

    //  Shunt messages out to our own subscribers
    while (1) {
        while (1) {
            zmq::message_t message;
            int more;
            size_t more_size = sizeof (more);

            //  Process all parts of the message
            frontend.recv(&message);
            frontend.getsockopt( ZMQ_RCVMORE, &more, &more_size);
            backend.send(message, more? ZMQ_SNDMORE: 0);
            if (!more)
                break;      //  Last message part
        }
    }
    return 0;
}
