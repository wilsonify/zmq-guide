/*
 *
 *  Weather proxy device in Scala
 *
 * @author Vadim Shalts
 * @email vshalts@gmail.com
*/

import org.zeromq.ZMQ

object wuproxy {

  def main(args: Array[String]) {

    //  Prepare our context and sockets
    var context = ZMQ.context(1)

    //  This is where the weather server sits
    var frontend = context.socket(ZMQ.SUB)
    frontend.connect(sys.env.getOrElse("WU_FRONTEND_ENDPOINT", "tcp://127.0.0.1:5556"))

    //  This is our public endpoint for subscribers
    var backend = context.socket(ZMQ.PUB)
    backend.bind(sys.env.getOrElse("WU_BACKEND_ENDPOINT", "tcp://*:8100"))

    //  Subscribe on everything
    frontend.subscribe("".getBytes)

    //  Shunt messages out to our own subscribers
    while (!Thread.currentThread.isInterrupted) {
      var more = false
      do {
        var message = frontend.recv(0)
        more = frontend.hasReceiveMore
        backend.send(message, if (more) ZMQ.SNDMORE else 0)
      } while(more)
    }

    frontend.close()
    backend.close()
    context.term()
  }
}
