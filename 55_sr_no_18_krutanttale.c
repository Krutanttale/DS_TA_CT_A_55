#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#define ALPHABET_SIZE 26

struct TrieNode
{
    struct TrieNode *children[ALPHABET_SIZE];
    bool isEndOfWord;
};

struct TrieNode *createNode() {
    struct TrieNode *pNode = NULL;

    pNode = (struct TrieNode *)malloc(sizeof(struct TrieNode));

    if (pNode) {
        int i;
        pNode->isEndOfWord = false;
        for (i = 0; i < ALPHABET_SIZE; i++) {
            pNode->children[i] = NULL;
        }
    }

    return pNode;
}

void insert(struct TrieNode *root, const char *key) {
    int level;
    int length = strlen(key);
    int index;
    struct TrieNode *pCrawl = root;

    for (level = 0; level < length; level++) {
        char ch = tolower(key[level]);
        if (ch < 'a' || ch > 'z') continue;

        index = ch - 'a';

        if (!pCrawl->children[index]) {
            pCrawl->children[index] = createNode();
        }

        pCrawl = pCrawl->children[index];
    }

    pCrawl->isEndOfWord = true;
}

bool search(struct TrieNode *root, const char *key) {
    int level;
    int length = strlen(key);
    int index;
    struct TrieNode *pCrawl = root;

    for (level = 0; level < length; level++) {
        char ch = tolower(key[level]);
        if (ch < 'a' || ch > 'z') return false;

        index = ch - 'a';

        if (!pCrawl->children[index]) {
            return false;
        }

        pCrawl = pCrawl->children[index];
    }

    return (pCrawl != NULL && pCrawl->isEndOfWord);
}

int main() {
    char keys[][8] = {"the", "a", "there", "answer", "any", "by", "bye"};
    int n = sizeof(keys) / sizeof(keys[0]);

    struct TrieNode *root = createNode();

    int i;
    for (i = 0; i < n; i++) {
        insert(root, keys[i]);
    }

    printf("--- Trie Search Results ---\n");

    search(root, "the") ? printf("the -- Found\n") : printf("the -- Not Found\n");
    search(root, "these") ? printf("these -- Found\n") : printf("these -- Not Found\n");
    search(root, "there") ? printf("there -- Found\n") : printf("there -- Not Found\n");
    search(root, "a") ? printf("a -- Found\n") : printf("a -- Not Found\n");
    search(root, "bye") ? printf("bye -- Found\n") : printf("bye -- Not Found\n");
    search(root, "by") ? printf("by -- Found\n") : printf("by -- Not Found\n");
    search(root, "answer") ? printf("answer -- Found\n") : printf("answer -- Not Found\n");
    search(root, "ans") ? printf("ans -- Found\n") : printf("ans -- Not Found\n");

    return 0;
}
