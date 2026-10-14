class Solution {
public:
    Node* copyRandomList(Node* head) {
        unordered_map<Node*,Node*> mp;
        Node* tHead = head;

        while(tHead != NULL) {
            Node* curr = new Node(tHead -> val);
            mp[tHead] = curr;
            tHead = tHead -> next; 
        }

        tHead = head;

        while(tHead != NULL) {
            Node* curr = mp[tHead];
            if(tHead -> random != NULL) 
              curr -> random = mp[tHead -> random];
            curr -> next = mp[tHead -> next];    
            tHead = tHead -> next;  
        }

        return mp[head];
    }
};