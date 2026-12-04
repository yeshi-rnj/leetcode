class Solution {
public:
    string largestMerge(string word1, string word2) {
        int i = 0, j = 0, n = word1.size(), m = word2.size();
        string merge;
        merge.reserve(n + m);
        while (i < n && j < m) {
            if (word1.compare(i, n - i, word2, j, m - j) > 0)
                merge += word1[i++];
            else
                merge += word2[j++];
        }
        merge += word1.substr(i);
        merge += word2.substr(j);
        return merge;
    }
};