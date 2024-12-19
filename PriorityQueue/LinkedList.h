#pragma once
#include <iostream>
template <typename T>
class LinkedList
{
public:
	struct Node
	{
		Node* previous{nullptr};
		Node* next{nullptr};

		T data;
	};

protected:
	Node* begin_;
	Node* end_;

public:
	LinkedList() : begin_(nullptr), end_(nullptr) {}

	Node* begin() { return begin_; }
	Node* end() { return end_; }

	Node* cbegin() const { return begin_; }
	Node* cend() const { return end_; }

	void push_front(const T& item)
	{
		Node* node = new Node();
		node->data = item;

		if (begin_ != nullptr)
		{
			begin_->previous = node;
			node->next = begin_;
		}
		else
		{
			end_ = node;
		}

		begin_ = node;
	}

	void push_back(const T& item)
	{
		Node* node = new Node();
		node->data = item;

		if (begin_ == nullptr && end_ == nullptr)
		{
			begin_ = node;
			end_ = node;
			return;
		}

		node->previous = end_;
		end_->next = node;

		end_ = node;
	}

	T pop_front()
	{
		if (begin_ == nullptr) {
			std::cout << "Queue is empty" << std::endl;
		}

		Node* node = begin_;
		T value = node->data;
		begin_ = node->next;

		if (begin_ != nullptr) {
			begin_->previous = nullptr;
		}
		else {
			end_ = nullptr; 
		}

		delete node; 
		return value;
	}

	T pop_back()
	{
		if (end_ == nullptr) {
			std::cout << "Queue is empty" << std::endl;
		}

		Node* node = end_;
		T value = node->data;
		end_ = node->previous;

		if (end_ != nullptr) {
			end_->next = nullptr;
		}
		else {
			begin_ = nullptr; 
		}

		delete node; 
		return value;
	}

	bool empty() const
	{
		return begin_ == nullptr;
	}

	size_t size() const
	{
		size_t counter = 0;

		Node* node = begin_;
		while (node != nullptr)
		{
			++counter;
			node = node->next;
		}

		return counter;
	}
	
};
