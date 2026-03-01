#include "enterprise_portfolio.h"

void runApplicationMenu(ProductList &productList, CompanyList &companyList, RelationList &relationList)
{
    int mainMenuChoice, viewMenuChoice, modifyMenuChoice;
    string companyName, productName, country, productType;
    int revenue;

    while (true)
    {
        cout << "\nMultinational Company Data Manager" << endl;
        cout << "1. View Data" << endl;
        cout << "2. Add Data" << endl;
        cout << "3. Delete Data" << endl;
        cout << "4. Exit" << endl;

        cin >> mainMenuChoice;

        if (mainMenuChoice == 1)
        {
            cout << "\n1. Show All Companies with Their Products" << endl;
            cout << "2. Show Products by Company" << endl;
            cout << "3. Show Companies by Product" << endl;
            cout << "4. Show Top 3 Companies (By Product Count)" << endl;
            cout << "5. Show Company List" << endl;
            cout << "6. Show Product List" << endl;

            cin >> viewMenuChoice;

            if (viewMenuChoice == 1)
            {
                displayRelations(relationList);
            }
            else if (viewMenuChoice == 2)
            {
                cout << "Enter Company Name: ";
                cin >> companyName;
                CompanyNodePtr companyNode = findCompany(companyList, companyName);
                if (companyNode != nullptr)
                {
                    displayProductsByCompany(relationList, companyNode);
                }
                else
                {
                    cout << "Company not found!" << endl;
                }
            }
            else if (viewMenuChoice == 3)
            {
                cout << "Enter Product Name: ";
                cin >> productName;
                ProductNodePtr productNode = findProduct(productList, productName);
                if (productNode != nullptr)
                {
                    displayCompaniesByProduct(relationList, productNode);
                }
                else
                {
                    cout << "Product not found!" << endl;
                }
            }
            else if (viewMenuChoice == 4)
            {
                displayTop3Companies(companyList, relationList);
            }
            else if (viewMenuChoice == 5)
            {
                displayCompanies(companyList);
            }
            else if (viewMenuChoice == 6)
            {
                displayProducts(productList);
            }
            else
            {
                cout << "Invalid option!" << endl;
            }
        }
        else if (mainMenuChoice == 2)
        {
            cout << "\n1. Add a Company" << endl;
            cout << "2. Add a Product" << endl;
            cout << "3. Add a Company-Product Relation" << endl;

            cin >> modifyMenuChoice;

            if (modifyMenuChoice == 1)
            {
                cout << "Enter Company Name: ";
                cin >> companyName;
                cout << "Enter Country: ";
                cin >> country;
                cout << "Enter Revenue: ";
                cin >> revenue;

                CompanyNodePtr companyNode = allocateCompany(companyName, country, revenue);
                addCompany(companyList, companyNode);
                cout << "Company added successfully!" << endl;
            }
            else if (modifyMenuChoice == 2)
            {
                cout << "Enter Product Name: ";
                cin >> productName;
                cout << "Enter Product Type: ";
                cin >> productType;

                ProductNodePtr productNode = allocateProduct(productName, productType);
                addProduct(productList, productNode);
                cout << "Product added successfully!" << endl;
            }
            else if (modifyMenuChoice == 3)
            {
                cout << "Enter Company Name: ";
                cin >> companyName;
                cout << "Enter Product Name: ";
                cin >> productName;

                CompanyNodePtr companyNode = findCompany(companyList, companyName);
                ProductNodePtr productNode = findProduct(productList, productName);

                if (companyNode != nullptr && productNode != nullptr)
                {
                    RelationNodePtr relationNode = allocateRelation(companyNode, productNode);
                    addRelation(relationList, relationNode);
                    cout << "Relation added successfully!" << endl;
                }
                else
                {
                    cout << "Company or Product not found!" << endl;
                }
            }
            else
            {
                cout << "Invalid option!" << endl;
            }
        }
        else if (mainMenuChoice == 3)
        {
            cout << "\n1. Delete a Company" << endl;
            cout << "2. Delete a Product" << endl;
            cout << "3. Delete a Relation" << endl;

            cin >> modifyMenuChoice;

            if (modifyMenuChoice == 1)
            {
                cout << "Enter Company Name: ";
                cin >> companyName;
                deleteCompany(companyList, relationList, companyName);
                cout << "Company deleted successfully!" << endl;
            }
            else if (modifyMenuChoice == 2)
            {
                cout << "Enter Product Name: ";
                cin >> productName;
                deleteProduct(productList, relationList, productName);
                cout << "Product deleted successfully!" << endl;
            }
            else if (modifyMenuChoice == 3)
            {
                cout << "Enter Company Name: ";
                cin >> companyName;
                cout << "Enter Product Name: ";
                cin >> productName;
                deleteRelation(relationList, companyName, productName);
                cout << "Relation deleted successfully!" << endl;
            }
            else
            {
                cout << "Invalid option!" << endl;
            }
        }
        else if (mainMenuChoice == 4)
        {
            cout << "Exiting program. Goodbye!" << endl;
            break;
        }
        else
        {
            cout << "Invalid option!" << endl;
        }
    }
}
