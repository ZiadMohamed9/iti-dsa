#include <cctype>
#include <iostream>
#include <string>
#include <vector>

class Dictionary
{
    struct Node
    {
        std::string key;
        std::string value;
        Node *next;
    };

    std::vector<Node *> buckets;
    std::size_t count = 0;

    // djb2 string hash
    static std::size_t hash(const std::string &key)
    {
        std::size_t h = 5381;
        for (unsigned char c : key)
            h = h * 33 + c;
        return h;
    }

    std::size_t indexOf(const std::string &key) const
    {
        return hash(key) % buckets.size();
    }

    // Double the table and relink the existing nodes (no reallocation of nodes).
    void rehash()
    {
        std::vector<Node *> old(buckets.size() * 2, nullptr);
        old.swap(buckets);
        for (Node *node : old)
        {
            while (node)
            {
                Node *next = node->next;
                std::size_t i = indexOf(node->key);
                node->next = buckets[i];
                buckets[i] = node;
                node = next;
            }
        }
    }

public:
    explicit Dictionary(std::size_t capacity = 8)
        : buckets(capacity ? capacity : 1, nullptr) {}

    ~Dictionary()
    {
        for (Node *node : buckets)
        {
            while (node)
            {
                Node *next = node->next;
                delete node;
                node = next;
            }
        }
    }

    // Copying would double-delete the nodes, so forbid it.
    Dictionary(const Dictionary &) = delete;
    Dictionary &operator=(const Dictionary &) = delete;

    // Returns true if a new key was added, false if an existing one was updated.
    bool insert(const std::string &key, const std::string &value)
    {
        for (Node *n = buckets[indexOf(key)]; n; n = n->next)
        {
            if (n->key == key)
            {
                n->value = value;
                return false;
            }
        }
        if ((count + 1) * 4 > buckets.size() * 3)
            rehash(); // load factor > 0.75
        std::size_t i = indexOf(key);
        buckets[i] = new Node{key, value, buckets[i]};
        ++count;
        return true;
    }

    // Returns nullptr if the key is not found.
    const std::string *search(const std::string &key) const
    {
        for (Node *n = buckets[indexOf(key)]; n; n = n->next)
            if (n->key == key)
                return &n->value;
        return nullptr;
    }

    bool remove(const std::string &key)
    {
        // Pointer-to-pointer handles head and middle nodes the same way.
        for (Node **link = &buckets[indexOf(key)]; *link; link = &(*link)->next)
        {
            if ((*link)->key == key)
            {
                Node *target = *link;
                *link = target->next;
                delete target;
                --count;
                return true;
            }
        }
        return false;
    }

    void display() const
    {
        if (count == 0)
        {
            std::cout << "Dictionary is empty.\n";
            return;
        }
        for (std::size_t i = 0; i < buckets.size(); ++i)
            for (Node *n = buckets[i]; n; n = n->next)
                std::cout << "[" << i << "] " << n->key << ": " << n->value << '\n';
        std::cout << "keys: " << count << ", buckets: " << buckets.size() << '\n';
    }
};

// Reads one line; returns false on end of input.
bool prompt(const std::string &label, std::string &out)
{
    std::cout << label;
    return static_cast<bool>(std::getline(std::cin, out));
}

std::string toLower(std::string s)
{
    for (char &c : s)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

int main()
{
    Dictionary dict;
    std::string choice, key, value;

    while (prompt("\n1) Add/Update  2) Search  3) Delete  4) Show all  0) Exit\n> ", choice))
    {
        if (choice == "0")
            break;

        if (choice == "4")
        {
            dict.display();
            continue;
        }
        if (choice != "1" && choice != "2" && choice != "3")
        {
            std::cout << "Invalid choice.\n";
            continue;
        }

        if (!prompt("key: ", key))
            break;
        key = toLower(key); // case-insensitive lookup
        if (key.empty())
        {
            std::cout << "key cannot be empty.\n";
            continue;
        }

        if (choice == "1")
        {
            if (!prompt("Meaning: ", value))
                break;
            std::cout << (dict.insert(key, value) ? "Added.\n" : "Updated.\n");
        }
        else if (choice == "2")
        {
            if (const std::string *found = dict.search(key))
                std::cout << key << ": " << *found << '\n';
            else
                std::cout << "Not found.\n";
        }
        else
        {
            std::cout << (dict.remove(key) ? "Deleted.\n" : "Not found.\n");
        }
    }
}