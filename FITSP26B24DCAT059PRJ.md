# Project Lý thuyết Thông tin - Part #2

Repository Github: [d1nhdwc](https://github.com/d1nhdwc/Fundamentals-of-Information-Theory-ELE1319-Homework)

## Đề bài

**Part #2**

1. **(a) Bài toán mã hóa thống kê tối ưu:** Cho trước một nguồn rời rạc, xác định tập độ dài các từ mã thỏa mãn bài toán mã hóa thống kê tối ưu.
2. **(b)** Cho một bộ mã, kiểm tra xem bộ mã đó có thể là kết quả của phương pháp mã hóa Huffman hay không.
3. **(c)** Xây dựng minh họa quá trình mã hóa và giải mã của phương pháp mã hóa Shannon.

## Thông tin môn học

- **Môn:** Lý thuyết Thông tin PTIT
- **Giảng viên:** Phạm Văn Sự
- **Mã lớp:** CT03, nhóm 9

## Thành viên

- Hoàng Hải Đăng - B24DCAT038
- Đinh Văn Đức - B24DCAT059
- Trần Duy Tân - B24DCAT246

## Cấu trúc thư mục

```text
Project_LTTT/
|-- README.md
|-- FITSP26B24DCAT059PRJ.md
|-- a_Ma-hoa-thong-ke-toi-uu/
|   |-- code.cpp
|   |-- 1.in ... 8.in
|   |-- 1.out ... 8.out
|   `-- TESTCASE_NOTES.md
|-- b_Kiem-tra-ma-Huffman/
|   |-- code.cpp
|   |-- 1.in ... 10.in
|   |-- 1.out ... 10.out
|   `-- TESTCASE_NOTES.md
`-- c_Giai-ma-Giai-ma-Shannon/
    |-- code.cpp
    |-- 1.in ... 8.in
    |-- 1.out ... 8.out
    `-- TESTCASE_NOTES.md
```

Các thư mục con tương ứng với ba yêu cầu của đề bài. Mỗi thư mục có file `code.cpp`, các testcase `.in`, output mẫu `.out`, và file `TESTCASE_NOTES.md` ghi chú ngắn gọn ý nghĩa từng testcase.

## Thiết kế chung

Dự án được thiết kế theo hướng tách riêng từng bài toán thành một chương trình C++ độc lập. Cách tách này giúp việc kiểm thử rõ ràng: mỗi phần có input, output và bộ testcase riêng, không phụ thuộc vào trạng thái của phần khác.

Ngôn ngữ sử dụng là C++ vì phù hợp với yêu cầu thuật toán, dễ biên dịch bằng `g++`, và hỗ trợ đầy đủ các cấu trúc dữ liệu cần thiết như `vector`, `set`, `map`, `trie`, sắp xếp và tính toán số thực.

## Ý tưởng giải quyết

### Phần a - Mã hóa thống kê tối ưu

Chương trình nhận vào số tin nguồn `n` và dãy xác suất `p1, p2, ..., pn`. Sau đó kiểm tra dữ liệu hợp lệ: số tin nguồn trong giới hạn cho phép, mọi xác suất dương và tổng xác suất bằng 1.

Sau khi kiểm tra, chương trình sắp xếp xác suất giảm dần, tìm tập độ dài từ mã tối ưu sao cho thỏa bất đẳng thức Kraft và làm nhỏ nhất độ dài trung bình. Kết quả cuối cùng được ánh xạ lại theo thứ tự tin nguồn ban đầu, đồng thời in ra quá trình kiểm tra Kraft và tính độ dài trung bình.

### Phần b - Kiểm tra mã Huffman

Chương trình nhận vào một bộ từ mã nhị phân. Mỗi từ mã phải chỉ gồm các bit `0` và `1`, đồng thời không được trùng lặp.

Để kiểm tra tính prefix-free, chương trình xây dựng cây trie nhị phân từ các từ mã. Nếu có từ mã là tiền tố của từ mã khác, bộ mã bị loại. Sau đó chương trình tính tổng Kraft `sum(2^(-l_i))`; nếu tổng khác 1 thì cây mã chưa đầy đủ hoặc vi phạm điều kiện Kraft. Cuối cùng, chương trình kiểm tra mọi nút trong của trie có đúng hai con hay không để xác nhận cây mã là cây nhị phân đầy đủ.

### Phần c - Mã hóa và giải mã Shannon

Chương trình nhận vào một nguồn rời rạc gồm các tin nguồn một chữ cái và xác suất tương ứng. Sau khi kiểm tra tổng xác suất bằng 1, chương trình sắp xếp các tin nguồn theo xác suất giảm dần.

Với mỗi tin nguồn, chương trình tính xác suất tích lũy `F(x)`, độ dài mã `l(x) = ceil(-log2(p(x)))`, rồi lấy `l(x)` bit đầu trong phần nhị phân của `F(x)` để tạo mã Shannon. Sau đó chương trình tự tạo một chuỗi mẫu theo thứ tự input, mã hóa chuỗi mẫu, giải mã chuỗi bit thu được và in toàn bộ quá trình.

## Cài đặt

### Yêu cầu môi trường

- Hệ điều hành: Windows, Linux hoặc macOS.
- Trình biên dịch C++ hỗ trợ C++17, ví dụ `g++`.
- Git để clone mã nguồn từ GitHub.

Kiểm tra `g++`:

```powershell
g++ --version
```

### Clone dự án

```powershell
git clone https://github.com/d1nhdwc/Fundamentals-of-Information-Theory-ELE1319-Homework.git
cd Fundamentals-of-Information-Theory-ELE1319-Homework
```

Nếu đang làm việc trực tiếp trong thư mục đã tải sẵn, chỉ cần mở terminal tại thư mục gốc của project.

## Biên dịch chương trình

Từ thư mục gốc của project, có thể biên dịch từng phần như sau:

```powershell
g++ -std=c++17 .\a_Ma-hoa-thong-ke-toi-uu\code.cpp -o .\a_Ma-hoa-thong-ke-toi-uu\code.exe
g++ -std=c++17 .\b_Kiem-tra-ma-Huffman\code.cpp -o .\b_Kiem-tra-ma-Huffman\code.exe
g++ -std=c++17 .\c_Giai-ma-Giai-ma-Shannon\code.cpp -o .\c_Giai-ma-Giai-ma-Shannon\code.exe
```

Trên Linux hoặc macOS, thay `.\` bằng `./` và có thể bỏ phần mở rộng `.exe`.

## Cách chạy và kiểm tra tính đúng đắn

### Chạy từng testcase

Ví dụ chạy phần `b` với testcase 1:

```powershell
cd .\b_Kiem-tra-ma-Huffman
Get-Content .\1.in | .\code.exe
```

So sánh kết quả in ra với file `1.out`. Có thể làm tương tự với các thư mục `a_Ma-hoa-thong-ke-toi-uu` và `c_Giai-ma-Giai-ma-Shannon`.

### Kiểm tra phần a

Với code hiện tại, cách kiểm tra nhanh testcase 8 là:

```powershell
cd .\a_Ma-hoa-thong-ke-toi-uu
g++ -std=c++17 .\code.cpp -o .\code.exe
.\code.exe
```

Nếu muốn kiểm tra đủ 8 testcase theo cách tự động, nên comment hai dòng `freopen` trong `code.cpp`, biên dịch lại, rồi chạy:

```powershell
for ($i = 1; $i -le 8; $i++) {
    Get-Content ".\$i.in" | .\code.exe | Set-Content ".\actual_$i.out"
    Compare-Object (Get-Content ".\$i.out") (Get-Content ".\actual_$i.out")
}
```

### Kiểm tra hàng loạt phần b

```powershell
cd .\b_Kiem-tra-ma-Huffman
g++ -std=c++17 .\code.cpp -o .\code.exe

for ($i = 1; $i -le 10; $i++) {
    Get-Content ".\$i.in" | .\code.exe | Set-Content ".\actual_$i.out"
    Compare-Object (Get-Content ".\$i.out") (Get-Content ".\actual_$i.out")
}
```

Nếu `Compare-Object` không in ra khác biệt, testcase khớp output mẫu.

### Kiểm tra hàng loạt phần c

```powershell
cd .\c_Giai-ma-Giai-ma-Shannon
g++ -std=c++17 .\code.cpp -o .\code.exe

for ($i = 1; $i -le 8; $i++) {
    Get-Content ".\$i.in" | .\code.exe | Set-Content ".\actual_$i.out"
    Compare-Object (Get-Content ".\$i.out") (Get-Content ".\actual_$i.out")
}
```

## Triển khai để chạy chương trình

Dự án là các chương trình console C++ độc lập, nên không cần server, framework hoặc cơ sở dữ liệu. Cách triển khai đơn giản nhất là:

1. Clone repository về máy.
2. Cài `g++` hoặc dùng môi trường có sẵn như MSYS2 MinGW, MinGW-w64, GCC trên Linux, hoặc clang trên macOS.
3. Biên dịch từng `code.cpp` trong ba thư mục.
4. Chạy chương trình với các file `.in`.
5. So sánh output thực tế với các file `.out` đi kèm.

## Kết luận

Dự án đã chia bài toán thành ba phần độc lập đúng với yêu cầu Part #2. Phần `a` tìm tập độ dài tối ưu cho nguồn rời rạc, phần `b` kiểm tra một bộ mã có thể là mã Huffman hay không, và phần `c` minh họa đầy đủ quá trình lập mã Shannon, mã hóa và giải mã. Các testcase đi kèm giúp kiểm tra cả trường hợp hợp lệ, trường hợp biên và các dữ liệu sai thường gặp.
