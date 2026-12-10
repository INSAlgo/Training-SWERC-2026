// Works in O((N+M)*logN)

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Scanner;

public class UniformChemistryNPlusMlogN {
    public static void main(String[] args) {
        new UniformChemistryNPlusMlogN().run();
    }

    static final double PRECISION = 1e-13;

    private void run() {
        Scanner scanner = new Scanner(System.in);
        long n = scanner.nextLong();
        int m = scanner.nextInt();
        long[] s = new long[m];
        for (int i = 0; i < m; ++i) {
            s[i] = n - scanner.nextLong();
        }
        double[] got = new double[(int) n];
        List<double[]> ps = new ArrayList<>();
        {
            double[] zero = new double[(int) n];
            zero[0] = 1.0;
            ps.add(zero);
            for (int i = 0; i < got.length; ++i) got[i] += zero[i];
        }
        while (true) {
            double[] p = ps.get(ps.size() - 1);
            double[] np = new double[(int) n];
            double sum = p[0];
            double remains = 0;
            for (int i = 1; i < np.length; ++i) {
                np[i] = sum / i;
                got[i] += np[i];
                if (got[i] > 1 + PRECISION) throw new RuntimeException();
                remains = Math.max(remains, 1 - got[i]);
                sum += p[i];
            }
            ps.add(np);
            if (remains < PRECISION) break;
        }
        System.err.println("Max " + ps.size() + " steps");
        double[] sofar = new double[m];
        double[] res = new double[m];
        for (int step = 0; step < ps.size(); ++step) {
            double[] p = ps.get(step);
            double[] prefProd = new double[m + 1];
            double[] sufProd = new double[m + 1];
            prefProd[0] = 1;
            sufProd[0] = 1;
            for (int i = 1; i <= m; ++i) {
                prefProd[i] = prefProd[i - 1] * (1 - sofar[i - 1]);
                sufProd[i] = sufProd[i - 1] * (1 - sofar[m - i]);
            }
            for (int i = 0; i < m; ++i) {
                res[i] += p[(int) s[i]] * prefProd[i] * sufProd[m - 1 - i];
            }
            for (int i = 0; i < m; ++i) sofar[i] += p[(int) s[i]];
        }
        for (double x : res) System.out.print(x + " ");
        System.out.println();
    }
}
