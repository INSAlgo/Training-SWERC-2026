import java.util.*;

public class UniformChemistryContinuousApprox {
    public static void main(String[] args) {
        new UniformChemistryContinuousApprox().run();
    }

    static final int BUBEN = (int) 1e6;
    static final double EPS = 1e-17;

    private void run() {
        Scanner scanner = new Scanner(System.in);
        long n = scanner.nextLong();
        int m = scanner.nextInt();
        long[] s = new long[m];
        for (int i = 0; i < m; ++i) {
            s[i] = n - scanner.nextLong();
        }
        double[][] q = new double[m][];
        Map<Long, List<Integer>> small_to_where = new HashMap<>();
        for (int i = 0; i < m; ++i) if (s[i] <= BUBEN) {
            if (!small_to_where.containsKey(s[i])) {
                small_to_where.put(s[i], new ArrayList<>());
            }
            small_to_where.get(s[i]).add(i);
        }
        double[] p = null;
        double[] sums = new double[]{1.0};
        List<Integer> got = small_to_where.get((long) 0);
        if (got != null) {
            for (int j : got) q[j] = sums.clone();
        }
        for (int i = 1; i <= BUBEN; ++i) {
            double[] cur = new double[sums.length + 1];
            double koef = 1.0 / i;
            for (int j = 0; j < sums.length; ++j) {
                cur[j + 1] = sums[j] * koef;
            }
            if (cur[cur.length - 1] * n >= EPS) {
                sums = Arrays.copyOf(sums, cur.length);
            }
            got = small_to_where.get((long) i);
            if (got != null) {
                for (int j : got) q[j] = cur;
            }
            if (i == BUBEN) p = cur;
            for (int j = 0; j < sums.length; ++j) sums[j] += cur[j];
        }
        for (int qi = 0; qi < m; ++qi) {
            long x = s[qi];
            if (x <= BUBEN) {
                continue;
            }
            double a = (double) x / BUBEN;
            double loga = Math.log(a);
            double prod = 1;
            double inva = 1 / a;
            double[] cur = new double[0];
            for (int i = 1;; ++i) {
                double big = inva;
                if (i > 1) {
                    prod *= loga;
                    prod /= (i - 1);
                    big *= prod;
                    if (loga < i && big < EPS) break;
                }
                if (i + p.length - 1 > cur.length) cur = Arrays.copyOf(cur, i + p.length - 1);
                for (int j = 0; j < p.length; ++j) {
                    int k = i + j - 1;
                    cur[k] += big * p[j];
                }
            }
            q[qi] = cur;
        }
        double[] sofar = new double[m];
        Arrays.fill(sofar, 1.0);
        double[] res = new double[m];
        for (int i = 0;; ++i) {
            boolean any = false;
            for (int j = 0; j < m; ++j) {
                if (i >= q[j].length) continue;
                any = true;
                double cur = q[j][i];
                for (int k = 0; k < m; ++k) if (k != j) cur *= sofar[k];
                res[j] += cur;
            }
            if (!any) break;
            for (int j = 0; j < m; ++j) {
                if (i >= q[j].length) continue;
                sofar[j] -= q[j][i];
            }
        }
        for (double x : res) System.out.print(x + " ");
        System.out.println();
    }
}
