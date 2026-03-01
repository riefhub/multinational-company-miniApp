#include "enterprise_portfolio.h"

void createProductList(ProductList &productList)
{
    productList.first = nullptr;
    productList.last = nullptr;
};

ProductNodePtr allocateProduct(string name, string type)
{
    ProductNodePtr productNode = new ProductNode;

    productNode->info.name = name;
    productNode->info.type = type;
    productNode->next = nullptr;
    productNode->prev = nullptr;

    return productNode;
};

bool isProductListEmpty(ProductList productList)
{
    return (productList.first == nullptr);
}

void addProduct(ProductList &productList, ProductNodePtr productNode)
{
    if (isProductListEmpty(productList))
    {
        productList.first = productNode;
    }
    else
    {
        productNode->next = productList.first;
        productList.first = productNode;
    }
};

void deleteProduct(ProductList &productList, RelationList &relationList, string name)
{
    ProductNodePtr targetProduct = productList.first;
    ProductNodePtr previousProduct = nullptr;

    while (targetProduct != nullptr && targetProduct->info.name != name)
    {
        previousProduct = targetProduct;
        targetProduct = targetProduct->next;
    }

    if (targetProduct != nullptr)
    {
        RelationNodePtr relationNode = relationList.first;
        RelationNodePtr previousRelation = nullptr;

        while (relationNode != nullptr)
        {
            if (relationNode->product == targetProduct)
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

        if (previousProduct == nullptr)
        {
            productList.first = targetProduct->next;
        }
        else
        {
            previousProduct->next = targetProduct->next;
        }
        delete targetProduct;
    }
}

ProductNodePtr findProduct(ProductList productList, string name)
{
    ProductNodePtr productNode = productList.first;
    while (productNode != nullptr)
    {
        if (productNode->info.name == name)
            return productNode;
        productNode = productNode->next;
    }
    return nullptr;
}

void displayProducts(ProductList productList)
{
    ProductNodePtr productNode = productList.first;
    while (productNode != nullptr)
    {
        cout << "Product Name: " << productNode->info.name << ", Type: " << productNode->info.type << endl;
        productNode = productNode->next;
    }
}

void displayProductsByCompany(RelationList relationList, CompanyNodePtr companyNode)
{
    RelationNodePtr relationNode = relationList.first;
    cout << "Products by Company " << companyNode->info.name << ":" << endl;
    while (relationNode != nullptr)
    {
        if (relationNode->company == companyNode)
        {
            cout << "- " << relationNode->product->info.name << endl;
        }
        relationNode = relationNode->next;
    }
}
