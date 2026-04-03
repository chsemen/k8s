package sidecar;

import java.io.BufferedOutputStream;
import java.io.IOException;
import java.net.ServerSocket;
import java.net.Socket;
import java.nio.charset.StandardCharsets;
import java.util.logging.Logger;

public class LiteServer {
    private static final Logger log = Logger.getLogger(LiteServer.class.getName());

    public static void main(String[] args) {
        log.info("LiteServer container Started");

        try {
            final ServerSocket serverSocket = new ServerSocket(9999);

            Runtime.getRuntime().addShutdownHook(new Thread(() -> {
                log.info("LiteServer container stopped");
                try {
                    serverSocket.close();
                } catch (IOException e) {
                    e.printStackTrace();
                }
            }));

            byte[] content = "Ok from LiteServer!".getBytes(StandardCharsets.UTF_8);

            while (true) {
                try (
                        Socket socket = serverSocket.accept();
                        BufferedOutputStream out = new BufferedOutputStream(socket.getOutputStream())
                ) {
                    log.info("connection received");
                    out.write((
                            "HTTP/1.1 200 OK\r\n"
                                    + "Content-Length: " + content.length + "\r\n"
                                    + "Connection: close\r\n"
                                    + "\r\n")
                            .getBytes(StandardCharsets.UTF_8));
                    out.write(content);
                    out.flush();
                } catch (IOException e) {
                    e.printStackTrace();
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
}
