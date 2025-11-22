import java.io.*;
import java.net.*;

public class Server {
    public static void main(String[] args) {
        int port = 5000;

        try (ServerSocket serverSocket = new ServerSocket(port)) {
            System.out.println("Server started on port " + port);

            while (true) {
                Socket clientSocket = serverSocket.accept();
                System.out.println("Client connected: " + clientSocket.getInetAddress());

                BufferedReader in = new BufferedReader(new InputStreamReader(clientSocket.getInputStream()));
                PrintWriter out = new PrintWriter(clientSocket.getOutputStream(), true);

                double num1 = 0, num2 = 0;
                String operator = "";

                // Read first number
                String line = in.readLine();
                if (line.startsWith("NUMBER:")) {
                    num1 = Double.parseDouble(line.split(":")[1]);
                }

                // Read second number
                line = in.readLine();
                if (line.startsWith("NUMBER:")) {
                    num2 = Double.parseDouble(line.split(":")[1]);
                }

                // Read operator
                line = in.readLine();
                if (line.startsWith("OPERATOR:")) {
                    operator = line.split(":")[1];
                }

                // Perform calculation
                try {
                    double result = switch (operator) {
                        case "+" -> num1 + num2;
                        case "-" -> num1 - num2;
                        case "*" -> num1 * num2;
                        case "/" -> {
                            if (num2 == 0) throw new ArithmeticException("Division by zero");
                            yield num1 / num2;
                        }
                        default -> throw new IllegalArgumentException("Invalid operator");
                    };
                    out.println("RESULT:" + result);
                } catch (Exception e) {
                    out.println("ERROR:" + e.getMessage());
                }

                clientSocket.close();
            }

        } catch (IOException e) {
            e.printStackTrace();
        }
    }
}
