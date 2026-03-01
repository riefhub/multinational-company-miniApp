#include <iostream>
#include "enterprise_portfolio.h"
using namespace std;

int main()
{
    // Initialize lists
    ProductList productList;
    CompanyList companyList;
    RelationList relationList;

    // Set initial empty state
    createProductList(productList);
    createCompanyList(companyList);
    createRelationList(relationList);

    // Launch interactive menu
    runApplicationMenu(productList, companyList, relationList);

    return 0;
}
