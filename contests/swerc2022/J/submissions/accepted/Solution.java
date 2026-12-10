import java.util.*;
import java.lang.Math;

public class Solution {
    static class Graph {
        class ParityNode {
            Integer node;
            boolean parity;
        
            ParityNode(Integer node, boolean parity) {
                this.node = node;
                this.parity = parity;
            }
        }
        
        final Integer INF = 1000000;
    
        Integer n;
        List<List<List<ParityNode>>> adjLists;
    
        Graph(Integer n) {
            this.n = n;
            adjLists = new ArrayList<List<List<ParityNode>>>();
            for (Integer k = 0; k < 2; ++k) {
                adjLists.add(new ArrayList<>());
                for (Integer i = 0; i <= n; ++i) {
                    adjLists.get(k).add(new ArrayList<>());
                }
            }
        }
    
        void pushEdges(Integer u, Integer v, Boolean sameColor) {
            adjLists.get(0).get(u).add(new ParityNode(v, !sameColor));
            adjLists.get(0).get(v).add(new ParityNode(u, !sameColor));
            adjLists.get(1).get(u).add(new ParityNode(v, sameColor));
            adjLists.get(1).get(v).add(new ParityNode(u, sameColor));
        }
    
        List<List<Integer>> bfs(Integer r) {
            List<List<Integer>> distances = new ArrayList<List<Integer>>();
            for (Integer i = 0; i <= n; ++i) {
                distances.add(new ArrayList<>(List.of(INF, INF)));
            }
            Queue<ParityNode> bfsQueue = new LinkedList<>();
    
            distances.get(r).set(0, 0);
            bfsQueue.add(new ParityNode(r, false));
    
            while (!bfsQueue.isEmpty()) {
                ParityNode head = bfsQueue.remove();
                Integer v = head.node;
                Integer p = Boolean.compare(head.parity, false);
                adjLists.get(p).get(v).forEach(neighbor -> {
                    Integer u = neighbor.node;
                    Integer q = Boolean.compare(neighbor.parity, false);
                    if (distances.get(u).get(q) == INF) {
                        distances.get(u).set(q, 1 + distances.get(v).get(p));
                        bfsQueue.add(new ParityNode(u, neighbor.parity));
                    }
                });
            }
    
            return distances;
        }
    }

    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);

        Integer n = scanner.nextInt();
        Integer m = scanner.nextInt();
        Integer k = scanner.nextInt();

        List<Integer> c = new ArrayList<>(List.of(0));
        for (Integer i = 1; i <= n; ++i) {
            c.add(scanner.nextInt());
        }
        
        Graph graph = new Graph(n);
        for (Integer i = 0; i < m; ++i) {
            Integer u = scanner.nextInt();
            Integer v = scanner.nextInt();
            graph.pushEdges(u, v, c.get(u) == c.get(v));
        }

        Integer diameter = 0;
        for (Integer r = 1; r <= n; ++r) {
            List<List<Integer>> distances = graph.bfs(r);
            for (Integer v = 1; v <= n; ++v) {
                for (Integer d = 0; d <= k; ++d) {
                    diameter = Math.max(diameter, Math.min(distances.get(v).get(0) + d, distances.get(v).get(1) + k - d));
                }
            }
        }

        System.out.println(diameter);
        scanner.close();
    }
}
