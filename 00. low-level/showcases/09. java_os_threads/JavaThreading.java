public class JavaThreading {
    public static void main(String[] args) throws InterruptedException {
        // kill -s SIGQUIT pid
        Thread worker = new Thread(() -> {
            long pid = ProcessHandle.current().pid();
            System.out.println(pid);

            try {
                Thread.sleep(Long.MAX_VALUE);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        });
        worker.setName("worker");
        worker.start();
        worker.join();
    }
}