#ifndef ENTERPRISE_PORTFOLIO_H_INCLUDED
#define ENTERPRISE_PORTFOLIO_H_INCLUDED

#include <iostream>

using namespace std;

typedef struct RelationNode *RelationNodePtr;
typedef struct CompanyNode *CompanyNodePtr;
typedef struct Company CompanyInfo;
typedef struct ProductNode *ProductNodePtr;
typedef struct Product ProductInfo;

struct RelationNode
{
    CompanyNodePtr company;
    ProductNodePtr product;
    RelationNodePtr next;
};

struct RelationList
{
    RelationNodePtr first;
};

struct Company
{
    string name, country;
    int revenue;
};

struct CompanyNode
{
    CompanyInfo info;
    CompanyNodePtr next;
};

struct CompanyList
{
    CompanyNodePtr first;
};

struct Product
{
    string name, type;
};

struct ProductNode
{
    ProductNodePtr prev;
    ProductInfo info;
    ProductNodePtr next;
};

struct ProductList
{
    ProductNodePtr first;
    ProductNodePtr last;
};

void runApplicationMenu(ProductList &productList, CompanyList &companyList, RelationList &relationList);
void createRelationList(RelationList &relationList);
RelationNodePtr allocateRelation(CompanyNodePtr companyNode, ProductNodePtr productNode);
void addRelation(RelationList &relationList, RelationNodePtr relationNode);
void deleteRelation(RelationList &relationList, string companyName, string productName);
RelationNodePtr findRelation(RelationList relationList, CompanyNodePtr companyNode, ProductNodePtr productNode);
void displayRelations(RelationList relationList);
bool isRelationListEmpty(RelationList relationList);
void createCompanyList(CompanyList &companyList);
CompanyNodePtr allocateCompany(string name, string country, int revenue);
void addCompany(CompanyList &companyList, CompanyNodePtr companyNode);
void deleteCompany(CompanyList &companyList, RelationList &relationList, string name);
CompanyNodePtr findCompany(CompanyList companyList, string name);
void displayCompanies(CompanyList companyList);
void displayCompaniesByProduct(RelationList relationList, ProductNodePtr productNode);
void displayTop3Companies(CompanyList companyList, RelationList relationList);
bool isCompanyListEmpty(CompanyList companyList);
void createProductList(ProductList &productList);
ProductNodePtr allocateProduct(string name, string type);
void addProduct(ProductList &productList, ProductNodePtr productNode);
void deleteProduct(ProductList &productList, RelationList &relationList, string name);
ProductNodePtr findProduct(ProductList productList, string name);
void displayProducts(ProductList productList);
void displayProductsByCompany(RelationList relationList, CompanyNodePtr companyNode);
bool isProductListEmpty(ProductList productList);

#endif // ENTERPRISE_PORTFOLIO_H_INCLUDED
