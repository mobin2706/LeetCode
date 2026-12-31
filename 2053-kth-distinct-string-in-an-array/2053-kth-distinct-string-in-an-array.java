class Solution {
    public String kthDistinct(String[] arr, int k) {
        Set<String> set = new HashSet<>();
        Set<String> dup = new HashSet<>();

        for (String s : arr) {
            if (!set.add(s)) {
                dup.add(s);
            }
        }

        for (String s : arr) {
            if (!dup.contains(s)) {
                k--;
            }

            if (k == 0) {
                return s;
            }
        }

        return "";
    }
}