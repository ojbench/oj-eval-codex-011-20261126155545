#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {
/**
 * @brief a container like std::priority_queue which is a heap internal.
 * **Exception Safety**: The `Compare` operation might throw exceptions for certain data.
 * In such cases, any ongoing operation should be terminated, and the priority queue should be restored to its original state before the operation began.
 */
template<typename T, class Compare = std::less<T>>
class priority_queue {
private:
	struct node {
		T value;
		node *left = nullptr, *right = nullptr;
		size_t rank = 1;
		explicit node(const T &value) : value(value) {}
	};
	node *root = nullptr;
	size_t count = 0;
	Compare compare;

	static size_t rank_of(const node *p) { return p ? p->rank : 0; }

	node *meld(node *a, node *b) {
		if (!a) return b;
		if (!b) return a;
		bool less;
		try {
			less = compare(a->value, b->value);
		} catch (...) {
			throw runtime_error();
		}
		if (less) {
			node *tmp = a;
			a = b;
			b = tmp;
		}
		// All comparisons occur on descent; only nonthrowing updates follow.
		a->right = meld(a->right, b);
		if (rank_of(a->left) < rank_of(a->right)) {
			node *tmp = a->left;
			a->left = a->right;
			a->right = tmp;
		}
		a->rank = rank_of(a->right) + 1;
		return a;
	}

	static void destroy(node *p) noexcept {
		// Rotate left children upward to delete without a recursion stack.
		while (p) {
			if (p->left) {
				node *next = p->left;
				p->left = next->right;
				next->right = p;
				p = next;
			} else {
				node *next = p->right;
				delete p;
				p = next;
			}
		}
	}

	static node *clone(const node *p) {
		node *result = nullptr;
		node **link = &result;
		try {
			// Recurse only through right children, whose ranks decrease.
			while (p) {
				*link = new node(p->value);
				(*link)->rank = p->rank;
				(*link)->right = clone(p->right);
				link = &(*link)->left;
				p = p->left;
			}
		} catch (...) {
			destroy(result);
			throw;
		}
		return result;
	}
public:
	/**
	 * @brief default constructor
	 */
	priority_queue() : compare() {}

	/**
	 * @brief copy constructor
	 * @param other the priority_queue to be copied
	 */
	priority_queue(const priority_queue &other) : compare(other.compare) {
		root = clone(other.root);
		count = other.count;
	}

	/**
	 * @brief deconstructor
	 */
	~priority_queue() { destroy(root); }

	/**
	 * @brief Assignment operator
	 * @param other the priority_queue to be assigned from
	 * @return a reference to this priority_queue after assignment
	 */
	priority_queue &operator=(const priority_queue &other) {
		if (this == &other) return *this;
		node *replacement = clone(other.root);
		try {
			compare = other.compare;
		} catch (...) {
			destroy(replacement);
			throw;
		}
		destroy(root);
		root = replacement;
		count = other.count;
		return *this;
	}

	/**
	 * @brief get the top element of the priority queue.
	 * @return a reference of the top element.
	 * @throws container_is_empty if empty() returns true
	 */
	const T & top() const {
		if (!root) throw container_is_empty();
		return root->value;
	}

	/**
	 * @brief push new element to the priority queue.
	 * @param e the element to be pushed
	 */
	void push(const T &e) {
		node *added = new node(e);
		try {
			root = meld(root, added);
		} catch (...) {
			delete added;
			throw;
		}
		++count;
	}

	/**
	 * @brief delete the top element from the priority queue.
	 * @throws container_is_empty if empty() returns true
	 */
	void pop() {
		if (!root) throw container_is_empty();
		node *old = root;
		root = meld(root->left, root->right);
		delete old;
		--count;
	}

	/**
	 * @brief return the number of elements in the priority queue.
	 * @return the number of elements.
	 */
	size_t size() const { return count; }

	/**
	 * @brief check if the container is empty.
	 * @return true if it is empty, false otherwise.
	 */
	bool empty() const { return count == 0; }

	/**
	 * @brief merge another priority_queue into this one.
	 * The other priority_queue will be cleared after merging.
	 * The complexity is at most O(logn).
	 * @param other the priority_queue to be merged.
	 */
	void merge(priority_queue &other) {
		if (this == &other) return;
		root = meld(root, other.root);
		count += other.count;
		other.root = nullptr;
		other.count = 0;
	}
};

}

#endif
