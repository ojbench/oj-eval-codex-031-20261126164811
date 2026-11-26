#ifndef PYLIST_H
#define PYLIST_H

#include <cstddef>
#include <memory>
#include <ostream>
#include <type_traits>
#include <unordered_set>
#include <utility>
#include <vector>

class pylist {
    using storage = std::vector<pylist>;
    std::shared_ptr<storage> list_;
    int integer_ = 0;

    struct storage_registry {
        std::vector<std::weak_ptr<storage>> lists;

        ~storage_registry() {
            // Keep every surviving node alive while breaking all cyclic edges.
            std::vector<std::shared_ptr<storage>> survivors;
            for (const auto &entry : lists) {
                if (auto node = entry.lock()) survivors.push_back(std::move(node));
            }
            for (const auto &node : survivors) node->clear();
        }
    };

    static std::shared_ptr<storage> make_storage() {
        static storage_registry registry;
        auto result = std::make_shared<storage>();
        registry.lists.push_back(result);
        return result;
    }

public:
    pylist() : list_(make_storage()) {}
    pylist(int value) : integer_(value) {}
    pylist(const pylist &) = default;

    // Copy before releasing storage: the source may be an element of *this.
    pylist &operator=(pylist other) {
        list_.swap(other.list_);
        std::swap(integer_, other.integer_);
        return *this;
    }

    operator int() const { return integer_; }

    void append(const pylist &value) { list_->push_back(value); }

    pylist pop() {
        pylist result = list_->back();
        list_->pop_back();
        return result;
    }

    // An exact index match avoids ambiguity with built-in indexing after int conversion.
    template <class Index>
    typename std::enable_if<std::is_integral<Index>::value, pylist &>::type
    operator[](Index index) {
        return (*list_)[static_cast<std::size_t>(index)];
    }

    template <class Index>
    typename std::enable_if<std::is_integral<Index>::value, const pylist &>::type
    operator[](Index index) const {
        return (*list_)[static_cast<std::size_t>(index)];
    }

    friend std::ostream &operator<<(std::ostream &out, const pylist &value) {
        if (!value.list_) return out << value.integer_;
        struct frame {
            const storage *list;
            std::size_t next;
        };
        std::vector<frame> stack;
        std::unordered_set<const storage *> active;
        stack.push_back({value.list_.get(), 0});
        active.insert(value.list_.get());
        out << '[';
        // Only ancestors count as cycles; repeated sibling lists print in full.
        while (!stack.empty()) {
            frame &current = stack.back();
            if (current.next == current.list->size()) {
                out << ']';
                active.erase(current.list);
                stack.pop_back();
                continue;
            }
            if (current.next != 0) out << ", ";
            const pylist &element = (*current.list)[current.next++];
            if (!element.list_) {
                out << element.integer_;
            } else if (!active.insert(element.list_.get()).second) {
                out << "[...]";
            } else {
                out << '[';
                stack.push_back({element.list_.get(), 0});
            }
        }
        return out;
    }
};

#endif
