// Works in O(M*log^3 N)

import java.util.Arrays;
import java.util.Scanner;

public class UniformChemistryFedericosMagicLessTerms {
    public static void main(String[] args) {
        new UniformChemistryFedericosMagicLessTerms().run();
    }

    // This solution only fails cases with m=1, since when there are at least 2 researchers, the probability
    // that both of them will need >80 steps is already a square of that for 1 researcher, and therefore
    // negligible.
    static final int BUBEN = 80;
    static final int BUBEN2 = 5;
    static final int BUBEN3 = 2;
    static final double PRECISION = 1e-13;

    double[] formalProd(double[] a, double[] b) {
        int n = a.length;
        double[] res = new double[n];
        for (int i = 0; i < n; ++i) {
            for (int j = 0; i + j < n; ++j) {
                res[i + j] += a[i] * b[j];
            }
        }
        return res;
    }

    double[] formalExp(double[] a) {
        if (a[0] != 0) throw new RuntimeException();
        int n = a.length;
        double[] prod = new double[n];
        prod[0] = 1;
        double[] res = new double[n];
        res[0] = 1;
        for (int i = 1; i < n; ++i) {
            prod = formalProd(prod, a);
            for (int j = 0; j < n; ++j) {
                prod[j] /= i;
                res[j] += prod[j];
            }
        }
        return res;
    }

    private void run() {
        Scanner scanner = new Scanner(System.in);
        long n = scanner.nextLong();
        int m = scanner.nextInt();
        long[] s = new long[m];
        for (int i = 0; i < m; ++i) {
            s[i] = n - scanner.nextLong();
        }
        double[][] precomputedInversePowerSums = new double[BUBEN][];
        double[] tmp = new double[(int) 1e6];
        for (int i = BUBEN2; i < BUBEN; ++i) {
            double cs = 0;
            for (int j = BUBEN3;; ++j) {
                double ncs = cs + Math.pow(j, -i);
                if (cs == ncs) {
                    precomputedInversePowerSums[i] = Arrays.copyOf(tmp, j);
                    break;
                }
                cs = ncs;
                tmp[j] = cs;
            }
        }
        double[][] ps = new double[BUBEN][m];
        for (int i = 0; i < m; ++i) {
            if (s[i] == 0) {
                ps[0][i] = 1;
                continue;
            }
            double[] inversePowerSums = new double[BUBEN];
            double a = BUBEN3;
            double b = s[i] - 1;
            if (a <= b) {
                for (int k = BUBEN - 1; k >= 2; --k) {
                    if (k >= BUBEN2) {
                        inversePowerSums[k] = precomputedInversePowerSums[k][(int) Math.min(s[i] - 1, precomputedInversePowerSums[k].length - 1)];
                    } else {
                        inversePowerSums[k] = (Math.pow(a, -(k - 1)) - Math.pow(b + 1, -(k - 1)));
                        double c = k - 1;
                        for (int j = k + 1; j < BUBEN; ++j) {
                            int by = j - (k - 1);
                            c *= j - 1;
                            c /= by;
                            inversePowerSums[k] += c * inversePowerSums[j];
                            c = -c;
                        }
                        inversePowerSums[k] /= k - 1;
                    }
                }
                inversePowerSums[1] = Math.log((b + 1) / a);
                for (int k = 2; k < BUBEN; ++k) {
                    double extra = inversePowerSums[k] / k;
                    if (k % 2 != 0) extra = -extra;
                    inversePowerSums[1] += extra;
                }
            }
            for (int v = 1; v < BUBEN3 && v < s[i]; ++v) {
                for (int k = 1; k < BUBEN; ++k) {
                    inversePowerSums[k] += Math.pow(v, -k);
                }
            }
            double[] logSum = new double[BUBEN];
            for (int k = 1; k < BUBEN; ++k) {
                logSum[k] = inversePowerSums[k] / k;
                if (k % 2 == 0) logSum[k] = -logSum[k];
            }
            double[] exponent = formalExp(logSum);
            for (int k = 1; k < BUBEN; ++k) {
                ps[k][i] = exponent[k - 1] / s[i];
            }
        }

        double[] sofar = new double[m];
        double[] res = new double[m];
        for (double[] p : ps) {
            double[] prefProd = new double[m + 1];
            double[] sufProd = new double[m + 1];
            prefProd[0] = 1;
            sufProd[0] = 1;
            for (int i = 1; i <= m; ++i) {
                prefProd[i] = prefProd[i - 1] * (1 - sofar[i - 1]);
                sufProd[i] = sufProd[i - 1] * (1 - sofar[m - i]);
            }
            for (int i = 0; i < m; ++i) {
                res[i] += p[i] * prefProd[i] * sufProd[m - 1 - i];
            }
            for (int i = 0; i < m; ++i) sofar[i] += p[i];
        }
        /*for (double x : sofar) {
            if (Math.abs(x - 1) > PRECISION) throw new RuntimeException();
        }*/
        for (double x : res) System.out.print(x + " ");
        System.out.println();
    }
}
