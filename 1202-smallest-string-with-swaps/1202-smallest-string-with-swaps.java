class Solution {
    int[] parent;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void union(int a, int b) {
        int x = find(a);
        int y = find(b);

        if (x != y)
            parent[x] = y;
    }

    public String smallestStringWithSwaps(String s, List<List<Integer>> pairs) {
        int n = s.length();
        parent = new int[n];

        for (int i = 0; i < n; i++)
            parent[i] = i;

        for (List<Integer> p : pairs)
            union(p.get(0), p.get(1));

        Map<Integer, List<Integer>> map = new HashMap<>();

        for (int i = 0; i < n; i++) {
            int root = find(i);
            map.computeIfAbsent(root, k -> new ArrayList<>()).add(i);
        }

        char[] ans = s.toCharArray();

        for (List<Integer> indices : map.values()) {
            char[] chars = new char[indices.size()];

            for (int i = 0; i < indices.size(); i++)
                chars[i] = s.charAt(indices.get(i));

            Arrays.sort(chars);

            for (int i = 0; i < indices.size(); i++)
                ans[indices.get(i)] = chars[i];
        }

        return new String(ans);
    }
}