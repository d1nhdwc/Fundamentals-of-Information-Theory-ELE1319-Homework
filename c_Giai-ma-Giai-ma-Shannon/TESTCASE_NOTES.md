# Ghi chú 8 testcase

Input là một nguồn rời rạc. Mỗi dòng sau `n` mô tả một **tin nguồn** `x_i` và xác suất xuất hiện tương ứng `p(x_i)`.

## Test 1 - Nguồn chỉ có 1 tin nguồn

Kiểm tra biên đặc biệt của Shannon: entropy bằng 0, nhưng chương trình vẫn cần gán mã `0` để có một từ mã hợp lệ.

## Test 2 - Hai tin nguồn đồng xác suất

Nguồn nhị phân cân bằng. Mỗi tin nguồn có xác suất 0.5 nên độ dài mã tối thiểu là 1 bit.

## Test 3 - Bốn tin nguồn đồng xác suất

Số tin nguồn là lũy thừa của 2, vì vậy các từ mã Shannon có cùng độ dài 2 và trùng với biểu diễn nhị phân của `F(x)`.

## Test 4 - Năm tin nguồn đồng xác suất

Số tin nguồn không phải lũy thừa của 2. Shannon sẽ gán độ dài `ceil(-log2(0.2)) = 3` cho tất cả tin nguồn, làm rõ sự khác biệt so với các cây mã tối ưu hơn.

## Test 5 - Phân bố dyadic

Tất cả xác suất đều là lũy thừa của `1/2`. Đây là trường hợp đẹp vì mã Shannon sinh ra các từ mã rất gọn và `F(x)` có biểu diễn nhị phân hữu hạn.

## Test 6 - Xác suất thập phân gần bằng nhau

Tổng xác suất bằng 1 với nhiều chữ số thập phân. Test này kiểm tra sai số số thực và thứ tự sắp xếp khi hai xác suất rất sát nhau.

## Test 7 - Nhiều tin nguồn và nhiều cặp bằng xác suất

Kiểm tra nguồn có 10 tin nguồn từ `A` đến `J`, đồng thời có nhiều cặp xác suất bằng nhau như `A`/`B`, `D`/`E`, `H`/`I`.

## Test 8 - Tổng xác suất sai

Tổng xác suất chỉ bằng 0.95, nên chương trình phải báo lỗi thay vì dùng một nguồn chưa được chuẩn hóa.
