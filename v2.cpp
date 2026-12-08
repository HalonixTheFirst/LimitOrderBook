#include <cstdint>
#include <vector>
#include <list>
#include <map>
#include <unordered_map>
#include <memory>

enum class Side{
  buy,
  sell,
};
using Quantity = uint16_t;
using Price = int32_t;
using OrderId =int32_t;
struct Order {
  Order() {
    orderId = 0;
    initialQuantity = 0;
    remainingQuantity = 0;
    price = 0;
    side=Side::buy;
  }
  Order(OrderId id_,Quantity qty_, Price price_, Side side_) {
    orderId = id_;
    initialQuantity = qty_;
    remainingQuantity = qty_;
    price = price_;
    side = side_;
  }

  void fill(Quantity qty_) {
    if (remainingQuantity >= qty_) remainingQuantity -= qty_;
  }
  [[nodiscard]] Quantity getFilledQuantity() const {
    return initialQuantity - remainingQuantity;
  }
  [[nodiscard]] bool isFilled() const {
    return remainingQuantity == 0;
  }
  [[nodiscard]] OrderId getOrderId() const {
    return orderId;
  }
  [[nodiscard]] Price getOrderPrice() const {
    return price;
  }
  [[nodiscard]] Side getOrderSide() const {
    return side;
  }
  [[nodiscard]] Quantity getRemainingQuantity() const {
    return remainingQuantity;
  }
private:
  OrderId orderId;
  Quantity initialQuantity;
  Quantity remainingQuantity;
  Price price;
  Side side;
};
class Node {
  public:
  Order order_;
  Node* next;
  Node* prev;
  explicit Node(const Order& order) {
    order_ = order;
    next=nullptr;
    prev=nullptr;
  }
};

class list_ {
public:

  Node* head =new Node(Order());
  Node* tail =new Node(Order());
  list_() {
    head->next= tail;
    tail->prev=head;
  }

  list_(list_& l) =delete;
  list_& operator=(const list_&) = delete;
  list_(list_&& other)  noexcept :head(other.head) ,tail(other.tail){
    other.head=nullptr;
    tail=other.tail;
    other.tail=nullptr;
  }
  Order getOrder(OrderId id) {

  }
  Node* addOrder(Order order_){
    Node* node = new Node(order_);
    node->prev = tail->prev;
    node->next = tail;
    tail->prev->next = node;
    tail->prev = node;
    return node;
  }
  void removeOrder(Node* node) {
    if (node==nullptr || node==head || node==tail ) return;
    Node* temp = node->prev;
    node->next->prev = temp;
    temp->next = node->next;
    delete node;

  }
  ~list_() {
    Node* cur =head;
    while (cur!=nullptr) {
      Node* next = cur->next;
      delete cur;
      cur =next;
    }
  }
};

class Orderbook {
public:
  std::map<Price,list_> asks;
  std::map<Price,list_,std::greater<>> bids;
  std::unordered_map<OrderId,Node*> mpp;
  void addOrder(Order order) {
    if (mpp.contains(order.getOrderId())) return;
  }
};
int main(){

}