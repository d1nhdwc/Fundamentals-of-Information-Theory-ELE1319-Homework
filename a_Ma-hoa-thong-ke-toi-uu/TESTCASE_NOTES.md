# Ghi chú 8 testcase

Input của bài mã hóa thống kê tối ưu là một nguồn rời rạc:

```text
n
p1 p2 ... pn
```

Trong đó `n` là số tin nguồn, còn `p_i` là xác suất xuất hiện của tin nguồn `x_i`. Dữ liệu hợp lệ khi mọi xác suất đều thỏa `0 < p_i <= 1` và tổng xác suất bằng 1.

## Test 1 - Nguồn hợp lệ đã sắp xếp giảm dần

Kiểm tra luồng xử lý chuẩn với 4 tin nguồn có xác suất giảm dần. Chương trình cần tìm tập độ dài tối ưu, kiểm tra Kraft và tính độ dài trung bình.

## Test 2 - Có xác suất bằng 0

Tổng xác suất bằng 1 nhưng có một xác suất bằng 0. Test này kiểm tra điều kiện từng xác suất phải dương.

## Test 3 - Tổng xác suất lớn hơn 1

Các xác suất riêng lẻ đều hợp lệ nhưng tổng bằng 1.1. Test này kiểm tra điều kiện chuẩn hóa của nguồn rời rạc.

## Test 4 - Năm tin nguồn đồng xác suất

Nguồn đều với 5 tin nguồn, trong khi 5 không phải lũy thừa của 2. Test này cho thấy các độ dài mã không thể bằng nhau hoàn toàn.

## Test 5 - Nguồn hợp lệ nhưng nhập chưa sắp xếp

Các xác suất hợp lệ nhưng không theo thứ tự giảm dần. Test này kiểm tra bước sắp xếp và ánh xạ kết quả về đúng thứ tự ban đầu.

## Test 6 - Nguồn chỉ có một tin nguồn

Trường hợp biên khi nguồn chỉ có một tin nguồn với xác suất 1. Chương trình vẫn gán độ dài mã là 1 để có một từ mã cụ thể.

## Test 7 - Nguồn lệch mạnh

Một tin nguồn có xác suất rất lớn so với các tin còn lại. Test này kiểm tra tính chất tin càng xác suất cao thì độ dài mã càng ngắn.

## Test 8 - Có xác suất âm

Tổng xác suất bằng 1 nhưng có một xác suất âm. Test này kiểm tra chương trình phải loại bỏ nguồn có xác suất không hợp lệ.
