#include <iostream>
#include <string>
using namespace std;

struct GLLNode {
    int flag;       // 0 = data, 1 = sublist
    string data;    // for atomic values
    GLLNode* down;  // for sublist
    GLLNode* next;  // next element
};

GLLNode* createAtom(string val) {
    GLLNode* temp = new GLLNode;
    temp->flag = 0;
    temp->data = val;
    temp->down = NULL;
    temp->next = NULL;
    return temp;
}

GLLNode* createSublist(GLLNode* sub) {
    GLLNode* temp = new GLLNode;
    temp->flag = 1;
    temp->data = "";
    temp->down = sub;
    temp->next = NULL;
    return temp;
}

void display(GLLNode* head) {
    cout << "{";
    while (head != NULL) {
        if (head->flag == 0) {
            cout << head->data;
        } else {
            display(head->down);
        }
        if (head->next != NULL) cout << ", ";
        head = head->next;
    }
    cout << "}";
}

int main() {
    // Construct innermost sets first
    GLLNode* emptySet = NULL;

    GLLNode* uv = createAtom("u");
    uv->next = createAtom("v");
    GLLNode* setUV = createSublist(uv);

    GLLNode* yz = createAtom("y");
    yz->next = createAtom("z");
    GLLNode* setYZ = createSublist(yz);

    // Build {r, s, t, {}, {u,v}, w, x, {y,z}, a1, b1}
    GLLNode* r = createAtom("r");
    r->next = createAtom("s");
    r->next->next = createAtom("t");

    GLLNode* subEmpty = createSublist(emptySet);
    r->next->next->next = subEmpty;

    subEmpty->next = setUV;
    setUV->next = createAtom("w");
    setUV->next->next = createAtom("x");
    setUV->next->next->next = setYZ;
    setYZ->next = createAtom("a1");
    setYZ->next->next = createAtom("b1");

    GLLNode* bigSet = createSublist(r);

    // Final set S = { p, q, {r,s,t,{}, {u,v}, w, x, {y,z}, a1, b1} }
    GLLNode* S = createAtom("p");
    S->next = createAtom("q");
    S->next->next = bigSet;

    cout << "Set S = ";
    display(S);
    cout << endl;

    return 0;
}
