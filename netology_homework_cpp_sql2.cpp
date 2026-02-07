
#include <Wt/Dbo/Dbo.h>
#include <Wt/Dbo/backend/Postgres.h>
#include <iostream>
#include <string>
#include <memory>
#include <vector>

namespace dbo = Wt::Dbo;

class Shop;
class Publisher;
class Book;
class Stock;
class Sale;

// publisher
class Publisher
{
public:
    std::string name;

    dbo::collection<dbo::ptr<Book>> books;

    template<class Action>
    void persist(Action& a)
    {
        dbo::field(a, name, "name");
        dbo::hasMany(a, books, dbo::ManyToOne, "publisher_id");
    }
};

// book
class Book
{
public:
    std::string title;
    dbo::ptr<Publisher> publisher;

    dbo::collection<dbo::ptr<Stock>> stocks;

    template<class Action>
    void persist(Action& a)
    {
        dbo::field(a, title, "title");
        dbo::belongsTo(a, publisher, "publisher_id");
        dbo::hasMany(a, stocks, dbo::ManyToOne, "book_id");
    }
};

// shop
class Shop
{
public:
    std::string name;
    std::string address;

    dbo::collection<dbo::ptr<Stock>> stocks;

    template<class Action>
    void persist(Action& a)
    {
        dbo::field(a, name, "name");
        dbo::field(a, address, "address");
        dbo::hasMany(a, stocks, dbo::ManyToOne, "shop_id");
    }
};

// stock
class Stock
{
public:
    int count;
    dbo::ptr<Book> book;
    dbo::ptr<Shop> shop;

    dbo::collection<dbo::ptr<Sale>> sales;

    template<class Action>
    void persist(Action& a)
    {
        dbo::field(a, count, "count");
        dbo::belongsTo(a, book, "book_id");
        dbo::belongsTo(a, shop, "shop_id");
        dbo::hasMany(a, sales, dbo::ManyToOne, "stock_id");
    }
};

// sale
class Sale
{
public:
    double price;
    std::string date_sale;
    int count;
    dbo::ptr<Stock> stock;

    template<class Action>
    void persist(Action& a)
    {
        dbo::field(a, price, "price");
        dbo::field(a, date_sale, "date_sale");
        dbo::field(a, count, "count");
        dbo::belongsTo(a, stock, "stock_id");
    }
};

// register templates
DBO_INSTANTIATE_TEMPLATES(Publisher)
DBO_INSTANTIATE_TEMPLATES(Book)
DBO_INSTANTIATE_TEMPLATES(Shop)
DBO_INSTANTIATE_TEMPLATES(Stock)
DBO_INSTANTIATE_TEMPLATES(Sale)


int main() {
    try
    {
        // connect to PostgreSQL
        std::string connStr = "host=localhost port=5432 dbname=bookstore_db user=postgres password=1234567";
        auto postgres = std::make_unique<dbo::backend::Postgres>(connStr);

        dbo::Session session;
        session.setConnection(std::move(postgres));

        // register classes
        session.mapClass<Publisher>("publishers");
        session.mapClass<Book>("books");
        session.mapClass<Shop>("shops");
        session.mapClass<Stock>("stocks");
        session.mapClass<Sale>("sales");

        // create tables
        std::cout << "Создание таблиц..." << std::endl;
        session.createTables();

        dbo::Transaction transaction(session);

        // create publishers
        auto publisher1 = session.add(std::make_unique<Publisher>());
        publisher1.modify()->name = "Penguin Random House";

        auto publisher2 = session.add(std::make_unique<Publisher>());
        publisher2.modify()->name = "HarperCollins";

        auto publisher3 = session.add(std::make_unique<Publisher>());
        publisher3.modify()->name = "Macmillan";

        // create shops
        auto shop1 = session.add(std::make_unique<Shop>());
        shop1.modify()->name = "Book Haven";
        shop1.modify()->address = "123 Main St";

        auto shop2 = session.add(std::make_unique<Shop>());
        shop2.modify()->name = "Literary Corner";
        shop2.modify()->address = "456 Oak Ave";

        auto shop3 = session.add(std::make_unique<Shop>());
        shop3.modify()->name = "Readers Paradise";
        shop3.modify()->address = "789 Pine Rd";

        // create books
        auto book1 = session.add(std::make_unique<Book>());
        book1.modify()->title = "The Great Gatsby";
        book1.modify()->publisher = publisher1;

        auto book2 = session.add(std::make_unique<Book>());
        book2.modify()->title = "To Kill a Mockingbird";
        book2.modify()->publisher = publisher2;

        auto book3 = session.add(std::make_unique<Book>());
        book3.modify()->title = "1984";
        book3.modify()->publisher = publisher1;

        auto book4 = session.add(std::make_unique<Book>());
        book4.modify()->title = "Pride and Prejudice";
        book4.modify()->publisher = publisher3;

        auto book5 = session.add(std::make_unique<Book>());
        book5.modify()->title = "The Catcher in the Rye";
        book5.modify()->publisher = publisher2;

        // create stocks
        auto stock1 = session.add(std::make_unique<Stock>());
        stock1.modify()->book = book1;
        stock1.modify()->shop = shop1;
        stock1.modify()->count = 10;

        auto stock2 = session.add(std::make_unique<Stock>());
        stock2.modify()->book = book1;
        stock2.modify()->shop = shop2;
        stock2.modify()->count = 5;

        auto stock3 = session.add(std::make_unique<Stock>());
        stock3.modify()->book = book2;
        stock3.modify()->shop = shop1;
        stock3.modify()->count = 8;

        auto stock4 = session.add(std::make_unique<Stock>());
        stock4.modify()->book = book3;
        stock4.modify()->shop = shop3;
        stock4.modify()->count = 12;

        auto stock5 = session.add(std::make_unique<Stock>());
        stock5.modify()->book = book4;
        stock5.modify()->shop = shop2;
        stock5.modify()->count = 6;

        auto stock6 = session.add(std::make_unique<Stock>());
        stock6.modify()->book = book5;
        stock6.modify()->shop = shop1;
        stock6.modify()->count = 7;

        auto stock7 = session.add(std::make_unique<Stock>());
        stock7.modify()->book = book5;
        stock7.modify()->shop = shop3;
        stock7.modify()->count = 3;

        // create sales
        auto sale1 = session.add(std::make_unique<Sale>());
        sale1.modify()->stock = stock1;
        sale1.modify()->price = 12.99;
        sale1.modify()->date_sale = "2026-01-15";
        sale1.modify()->count = 2;

        auto sale2 = session.add(std::make_unique<Sale>());
        sale2.modify()->stock = stock2;
        sale2.modify()->price = 11.50;
        sale2.modify()->date_sale = "2026-01-20";
        sale2.modify()->count = 1;

        transaction.commit();

        std::cout << "Database created and filled with data successfully!" << std::endl;
        std::cout << std::endl;

        // ask user to enter publisher
        std::string publisherName;
        std::cout << "Please, enter publisher name: ";
        std::cin >> publisherName;

        // find shops
        dbo::Transaction queryTransaction(session);

        try
        {

            auto query = session.query<dbo::ptr<Shop>>(
                "SELECT DISTINCT sh FROM shops sh "
                "JOIN stocks st ON sh.id = st.shop_id "
                "JOIN books b ON st.book_id = b.id "
                "JOIN publishers p ON b.publisher_id = p.id "
                "WHERE p.name = ?")
                .bind(publisherName);

            auto shops = query.resultList();

            std::cout << "\nShops that have books of \"" << publisherName << "\":" << std::endl;
            std::cout << std::endl;

            if (shops.size() == 0)
            {
                std::cout << "There is not such shops." << std::endl;
            }
            else
            {
                for (const dbo::ptr<Shop>& shop : shops)
                {
                    std::cout << "Shop: " << shop->name << std::endl;
                    std::cout << "Address: " << shop->address << std::endl;
                    std::cout << "------------------------------------------" << std::endl;
                }

                std::cout << "Shops number: " << shops.size() << std::endl;
            }

            queryTransaction.commit();

        }
        catch (const dbo::Exception& e)
        {
            std::cerr << "Some error happened: " << e.what() << std::endl;
            return 1;
        }

    }
    catch (const dbo::Exception& e)
    {
        std::cerr << "Error of Wt::Dbo: " << e.what() << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }

    return EXIT_SUCCESS;
}
