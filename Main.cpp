/*
 * @author: YuZhangWang
 * @date: 2022-06-18 15:51:52
 * @link: https://yuzhang.wang/
 */

#include <iostream>

using namespace std;

typedef struct BinaryTreeNode
{
    int Data;
    BinaryTreeNode *Lchild, *Rchild;
} BinaryTreeNode;

class BinaryTree
{
    BinaryTreeNode* Bt;

    void Create(BinaryTreeNode*& T);   // 创建一颗二叉树
    void Preorder(BinaryTreeNode* T);  // 先序历遍
    int Change(BinaryTreeNode*& T);    // 计算二叉树中度为1的结点个数;当二叉树度为2时，该结点的左右子树交换

public:
    void Createbittree();

    void Preordertree();

    int Changetree();
};

void BinaryTree::Create(BinaryTreeNode*& T)
{
    int Ch;
    cin >> Ch;
    if (Ch == -1)
    {
        T = NULL;
    }
    else
    {
        T = new BinaryTreeNode;
        T->Data = Ch;
        Create(T->Lchild);
        Create(T->Rchild);
    }
}

void BinaryTree::Createbittree()
{
    BinaryTreeNode* T;
    Create(T);
    Bt = T;
}

void BinaryTree::Preorder(BinaryTreeNode* T)
{
    if (T)
    {
        cout << T->Data << " ";
        Preorder(T->Lchild);
        Preorder(T->Rchild);
    }
}

void BinaryTree::Preordertree()
{
    BinaryTreeNode* T = Bt;
    Preorder(T);
}

int BinaryTree::Change(BinaryTreeNode*& T)
{
    BinaryTreeNode* Temp = new BinaryTreeNode;
    if (T == NULL)
    {
        return 0;
    }
    if ((T->Lchild == NULL && T->Rchild != NULL) || (T->Rchild == NULL && T->Lchild != NULL))
    {
        return 1 + Change(T->Lchild) + Change(T->Rchild);
    }
    if (T->Lchild != NULL && T->Rchild != NULL)
    {
        Temp = T->Lchild;
        T->Lchild = T->Rchild;
        T->Rchild = Temp;
        return Change(T->Lchild) + Change(T->Rchild);
    }
    return Change(T->Lchild) + Change(T->Rchild);
}

int BinaryTree::Changetree()
{
    BinaryTreeNode* T = Bt;
    return Change(T);
}

int main()
{
    BinaryTree Tt;
    cout << "请输入需要形成的二叉树:" << endl;
    Tt.Createbittree();

    cout << "该二叉树先序历遍结果为:" << endl;
    Tt.Preordertree();
    cout << endl;

    cout << "该二叉树中度为1的结点个数为:" << endl;
    cout << Tt.Changetree() << endl;

    cout << "该二叉树中结点度为2时，该结点的左右子树交换，交换结果为:" << endl;
    Tt.Preordertree();
    cout << endl;
}