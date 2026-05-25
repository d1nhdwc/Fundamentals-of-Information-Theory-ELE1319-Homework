# Ghi chú 10 testcase

Input của bài kiểm tra mã Huffman là một bộ từ mã nhị phân:

```text
n
code_1
code_2
...
code_n
```

Trong đó `n` là số từ mã. Mỗi từ mã chỉ được chứa các bit `0` và `1`. Chương trình kiểm tra các điều kiện chính: không trùng lặp, prefix-free, tổng Kraft bằng 1 và cây mã là cây nhị phân đầy đủ.

## Test 1 - Bộ mã Huffman cơ bản

Bộ mã `0, 10, 11` là prefix-free, có tổng Kraft bằng 1 và tạo thành cây nhị phân đầy đủ. Đây là ví dụ nhỏ nhất có các độ dài không bằng nhau.

## Test 2 - Bộ mã đều độ dài 2

Bốn từ mã `00, 01, 10, 11` phủ kín toàn bộ cây nhị phân mức 2. Test này kiểm tra trường hợp mã đều, đầy đủ và hợp lệ.

## Test 3 - Bộ mã lệch nhưng vẫn đầy đủ

Bộ mã `0, 10, 110, 111` có các độ dài khác nhau nhưng vẫn prefix-free và có tổng Kraft bằng 1. Test này kiểm tra một cây mã không cân bằng nhưng vẫn có thể là mã Huffman.

## Test 4 - Vi phạm prefix-free

Từ mã `0` là tiền tố của `01`, nên bộ mã không thể giải mã tức thời. Test này kiểm tra lỗi prefix-free dù tổng Kraft vẫn bằng 1.

## Test 5 - Cây mã chưa đầy đủ

Bộ mã `0, 10, 110` là prefix-free nhưng tổng Kraft chỉ bằng 0.875. Test này kiểm tra trường hợp vẫn có thể thêm từ mã khác, nên chưa phải một cây mã Huffman đầy đủ.

## Test 6 - Một từ mã độ dài 1

Chỉ có một từ mã `0`, tổng Kraft bằng 0.5. Test này kiểm tra cách chương trình xử lý trường hợp số lượng từ mã rất nhỏ.

## Test 7 - Có từ mã trùng lặp

Bộ mã có hai từ mã `10` giống nhau. Test này kiểm tra điều kiện mỗi từ mã trong bộ mã phải là duy nhất.

## Test 8 - Hai từ mã một bit

Bộ mã `0, 1` là bộ mã nhị phân đầy đủ đơn giản nhất. Test này kiểm tra trường hợp cây chỉ có đúng hai lá.

## Test 9 - Bộ mã nhiều lá, không cân bằng

Bộ mã có 7 từ mã với nhiều từ mã độ dài 3 và một từ mã độ dài 2. Test này kiểm tra bộ mã lớn hơn, prefix-free, tổng Kraft bằng 1 và cây vẫn đầy đủ.

## Test 10 - Một từ mã nhưng độ dài lớn hơn 1

Chỉ có một từ mã `010`, tổng Kraft bằng 0.125. Test này kiểm tra trường hợp một bộ mã quá thưa, không phủ kín cây mã và không thể xem là mã Huffman đầy đủ.
