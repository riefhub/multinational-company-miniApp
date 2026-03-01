#include "enterprise_portfolio.h"

void createRelationList(RelationList &relationList)
{
    relationList.first = nullptr;
};

RelationNodePtr allocateRelation(CompanyNodePtr companyNode, ProductNodePtr productNode)
{
    RelationNodePtr relationNode = new RelationNode;

    relationNode->company = companyNode;
    relationNode->product = productNode;
    relationNode->next = nullptr;

    return relationNode;
};

bool isRelationListEmpty(RelationList relationList)
{
    return (relationList.first == nullptr);
}

void addRelation(RelationList &relationList, RelationNodePtr relationNode)
{
    if (isRelationListEmpty(relationList))
    {
        relationList.first = relationNode;
    }
    else
    {
        relationNode->next = relationList.first;
        relationList.first = relationNode;
    }
};

void deleteRelation(RelationList &relationList, string companyName, string productName)
{
    RelationNodePtr relationNode = relationList.first;
    RelationNodePtr previousRelation = nullptr;

    while (relationNode != nullptr)
    {
        if (relationNode->company->info.name == companyName && relationNode->product->info.name == productName)
        {
            if (previousRelation == nullptr)
            {
                relationList.first = relationNode->next;
            }
            else
            {
                previousRelation->next = relationNode->next;
            }
            delete relationNode;
            return;
        }
        previousRelation = relationNode;
        relationNode = relationNode->next;
    }
}

RelationNodePtr findRelation(RelationList relationList, CompanyNodePtr companyNode, ProductNodePtr productNode)
{
    RelationNodePtr relationNode = relationList.first;
    while (relationNode != nullptr)
    {
        if (relationNode->company == companyNode && relationNode->product == productNode)
            return relationNode;
        relationNode = relationNode->next;
    }
    return nullptr;
}

void displayRelations(RelationList relationList)
{
    RelationNodePtr relationNode = relationList.first;
    while (relationNode != nullptr)
    {
        cout << "Company: " << relationNode->company->info.name << " - Product: " << relationNode->product->info.name << endl;
        relationNode = relationNode->next;
    }
}
