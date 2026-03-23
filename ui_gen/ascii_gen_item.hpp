std::string get_ascii_art(const std::string& item_type) {
    if (item_type == "WEAPON") {
        return R"(
   /\
  /  \
 |    |
 |____|
  |  |
  |  |
)";
    } else if (item_type == "OFFHAND") {
        return R"(
   ____
  |    |
  |____|
   |  |
   |  |
)";
    } else if (item_type == "RANGED") {
        return R"(
   ____
  |    |
  |____|
   \  /
    \/
)";
    } else if (item_type == "ARMOR") {
        return R"(
  _____
 /     \
|       |
|       |
 \_____/
  |   |
  |   |
)";
    } else if (item_type == "HELMET") {
        return R"(
       ___________________
      /.-------+-+-------.\
     //        :|:     :::\\
    //         :|:       ::\\
   //          :|:       :::\\
  //           :|:       ::::\\
 //            :|:         :::\\
((             :|:          :::))
||     _______/:|:\_______   ::||
||    /.-----.\:|:/.-----.\ :.:||
||   ((       ))|((       ))  :||
||    \\_    //:|:\\    _//   :||
||:     \\  (( :|: ))  //     :||
||::     \\  \\:|://  //     ::||
||::      \\  \\_//  //     :::||
||::       \\  `-'  //     ::::||
||::        ))     ((  <<()>>::||
||::       //       \\   ::::::||
((::      //         \\ :::::::))
 \\______//           \\______//
  `------'             `------'
)";
    } else if (item_type == "CLOAK") {
        return R"(
   ______
  /      \
 /        \
 |        |
 |        |
)";
    } else if (item_type == "GLOVES") {
        return R"(
   __ __
  |  |  |
  |__|__|
)";
    } else if (item_type == "BOOTS") {
        return R"(
   ____ ____
  |    |    |
  |____|____|
)";
    } else if (item_type == "RING") {
        return R"(
   ____
  /    \
 |      |
  \____/
)";
    } else if (item_type == "AMULET") {
        return R"(
    ____
   /    \
  |      |
   \____/
    |  |
)";
    } else if (item_type == "LIGHT") {
        return R"(
    __
   |  |
   |  |
   |__|
)";
    } else if (item_type == "SCROLL") {
        return R"(
  _______
 /       \
|         |
|         |
 \_______/
)";
    } else if (item_type == "BOOK") {
        return R"(
   _______
  |       |
  |_______|
)";
    } else if (item_type == "FLASK") {
        return R"(
    ____
   |    |
   |____|
    |  |
    |__|
)";
    } else if (item_type == "GOLD") {
        return R"(
   ______
  | GOLD |
   ------
)";
    } else if (item_type == "AMMUNITION") {
        return R"(
   ____
  |    |
  |____|
   |  |
)";
    } else if (item_type == "FOOD") {
        return R"(
   ____
  |    |
  |____|
  (____)
)";
    } else if (item_type == "WAND") {
        return R"(
    __
   |  |
   |  |
   |__|
)";
    } else if (item_type == "CONTAINER") {
        return R"(
   _______
  |       |
  |_______|
)";
    } else if (item_type == "STACK") {
        return R"(
   _______
  | STACK |
   -------
)";
    } else {
        return R"(
   ????
  ??????
   ????
)";
    }
}