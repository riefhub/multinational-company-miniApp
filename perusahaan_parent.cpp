#include "enterprise_portfolio.h"

void createCompanyList(CompanyList &companyList)
{
    companyList.first = nullptr;
};

CompanyNodePtr allocateCompany(string name, string country, int revenue)
{
    CompanyNodePtr companyNode = new CompanyNode;

    companyNode->info.name = name;
    companyNode->info.country = country;
    companyNode->info.revenue = revenue;
    companyNode->next = nullptr;

    return companyNode;
};

bool isCompanyListEmpty(CompanyList companyList)
{
    return (companyList.first == nullptr);
}

void addCompany(CompanyList &companyList, CompanyNodePtr companyNode)
{
    if (isCompanyListEmpty(companyList))
    {
        companyList.first = companyNode;
    }
    else
    {
        companyNode->next = companyList.first;
        companyList.first = companyNode;
    }
};

void deleteCompany(CompanyList &companyList, RelationList &relationList, string name)
{
    CompanyNodePtr targetCompany = companyList.first;
    CompanyNodePtr previousCompany = nullptr;

    while (targetCompany != nullptr && targetCompany->info.name != name)
    {
        previousCompany = targetCompany;
        targetCompany = targetCompany->next;
    }

    if (targetCompany != nullptr)
    {
        RelationNodePtr relationNode = relationList.first;
        RelationNodePtr previousRelation = nullptr;

        while (relationNode != nullptr)
        {
            if (relationNode->company == targetCompany)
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
                relationNode = (previousRelation == nullptr) ? relationList.first : previousRelation->next;
            }
            else
            {
                previousRelation = relationNode;
                relationNode = relationNode->next;
            }
        }

        if (previousCompany == nullptr)
        {
            companyList.first = targetCompany->next;
        }
        else
        {
            previousCompany->next = targetCompany->next;
        }
        delete targetCompany;
    }
}

CompanyNodePtr findCompany(CompanyList companyList, string name)
{
    CompanyNodePtr companyNode = companyList.first;
    while (companyNode != nullptr)
    {
        if (companyNode->info.name == name)
            return companyNode;
        companyNode = companyNode->next;
    }
    return nullptr;
}

void displayCompanies(CompanyList companyList)
{
    CompanyNodePtr companyNode = companyList.first;
    while (companyNode != nullptr)
    {
        cout << "Company Name: " << companyNode->info.name << ", Country: " << companyNode->info.country << ", Revenue: " << companyNode->info.revenue << endl;
        companyNode = companyNode->next;
    }
}

void displayCompaniesByProduct(RelationList relationList, ProductNodePtr productNode)
{
    RelationNodePtr relationNode = relationList.first;
    cout << "Companies producing Product " << productNode->info.name << ":" << endl;
    while (relationNode != nullptr)
    {
        if (relationNode->product == productNode)
        {
            cout << "- " << relationNode->company->info.name << endl;
        }
        relationNode = relationNode->next;
    }
}

void displayTop3Companies(CompanyList companyList, RelationList relationList)
{
    CompanyNodePtr topCompanies[3] = {nullptr, nullptr, nullptr};
    int topCounts[3] = {0, 0, 0};

    CompanyNodePtr companyNode = companyList.first;
    while (companyNode != nullptr)
    {
        int count = 0;
        RelationNodePtr relationNode = relationList.first;
        while (relationNode != nullptr)
        {
            if (relationNode->company == companyNode)
            {
                count++;
            }
            relationNode = relationNode->next;
        }

        for (int i = 0; i < 3; i++)
        {
            if (count > topCounts[i])
            {
                for (int j = 2; j > i; j--)
                {
                    topCounts[j] = topCounts[j - 1];
                    topCompanies[j] = topCompanies[j - 1];
                }
                topCounts[i] = count;
                topCompanies[i] = companyNode;
                break;
            }
        }

        companyNode = companyNode->next;
    }

    cout << "Top 3 Companies:" << endl;
    for (int i = 0; i < 3; i++)
    {
        if (topCompanies[i] != nullptr)
        {
            cout << i + 1 << ". " << topCompanies[i]->info.name << " with " << topCounts[i] << " products." << endl;
        }
    }
}
