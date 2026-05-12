# Project Lý thuyết Thông tin - Part #2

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

- `a_Ma-hoa-thong-ke-toi-uu/`: Xử lý bài toán mã hóa thống kê tối ưu.
- `b_Kiem-tra-ma-Huffman/`: Kiểm tra một bộ mã có thể là kết quả của mã hóa Huffman hay không.
- `c_Giai-ma-Giai-ma-Shannon/`: Minh họa quá trình mã hóa và giải mã Shannon.

## Ý tưởng giải quyết

### Phần a - Mã hóa thống kê tối ưu

Code trong thư mục `a_Ma-hoa-thong-ke-toi-uu` triển khai theo hướng xây dựng **mã Huffman** cho nguồn rời rạc đã cho.

Ý tưởng chính:

1. Nhập danh sách ký hiệu cùng xác suất xuất hiện.
2. Kiểm tra các xác suất đều dương và tổng xác suất bằng `1`.
3. Đưa từng ký hiệu vào hàng đợi ưu tiên theo xác suất tăng dần.
4. Lặp lại thao tác lấy ra hai nút có xác suất nhỏ nhất, ghép thành một nút cha mới có xác suất bằng tổng hai nút con.
5. Sau khi tạo xong cây Huffman, duyệt cây:
   - Rẽ trái gán bit `0`
   - Rẽ phải gán bit `1`
6. Mã của từng ký hiệu chính là đường đi từ gốc đến lá. Độ dài từ mã là số bit trên đường đi đó.
7. Từ bộ mã thu được, chương trình tính thêm:
   - Entropy `H(X)`
   - Độ dài trung bình `L`

Trường hợp đặc biệt:

- Nếu nguồn chỉ có đúng một ký hiệu, code gán trực tiếp mã `0` để vẫn có một từ mã hợp lệ.

Như vậy, tập độ dài từ mã tối ưu được suy ra trực tiếp từ cây Huffman sinh ra bởi chương trình.

### Phần b - Kiểm tra bộ mã có thể là mã Huffman

Code trong thư mục `b_Kiem-tra-ma-Huffman` không dựng lại xác suất nguồn, mà kiểm tra xem bộ mã đầu vào có thỏa các tính chất cần có để **có thể** là kết quả của mã Huffman hay không.

Ý tưởng chính:

1. Nhập số lượng từ mã và toàn bộ các từ mã nhị phân.
2. Kiểm tra dữ liệu hợp lệ:
   - Mỗi từ mã chỉ gồm `0` và `1`
   - Không có hai từ mã trùng nhau
3. Dựng một cây trie nhị phân từ các từ mã để kiểm tra tính **prefix-free**:
   - Không có từ mã nào là tiền tố của từ mã khác
4. Tính tổng Kraft:

   `K = sum(2^(-li))`

   với `li` là độ dài từ mã thứ `i`.

5. Kiểm tra `K = 1`, tương ứng với việc cây mã là cây đầy đủ.
6. Kiểm tra mọi nút trong của trie đều có đúng hai con, tức là cây nhị phân đầy đủ.
7. Nếu toàn bộ điều kiện đều đạt, chương trình kết luận bộ mã **có thể** là kết quả của mã hóa Huffman.

Trường hợp đặc biệt:

- Nếu chỉ có một từ mã, chương trình chỉ chấp nhận từ mã có độ dài `1`.

### Phần c - Minh họa mã hóa và giải mã Shannon

Code trong thư mục `c_Giai-ma-Giai-ma-Shannon` minh họa đầy đủ quá trình tạo mã Shannon, mã hóa văn bản và giải mã chuỗi bit thu được.

Ý tưởng chính:

1. Nhập một chuỗi ký tự đầu vào.
2. Đếm số lần xuất hiện của từng ký tự để tính xác suất.
3. Sắp xếp các ký tự theo xác suất giảm dần.
4. Với mỗi ký tự, tính:
   - Xác suất `p(x)`
   - Xác suất tích lũy `F(x)`
   - Độ dài mã `l(x) = ceil(-log2(p(x)))`
5. Để xử lý trường hợp chỉ có một ký hiệu, code đặt độ dài mã tối thiểu là `1`.
6. Chuyển phần thập phân của `F(x)` sang nhị phân và lấy đúng `l(x)` bit đầu để tạo mã Shannon cho ký tự đó.
7. Dùng bảng mã vừa tạo để:
   - Mã hóa từng ký tự của chuỗi gốc
   - In ra chuỗi mã hóa tích lũy sau từng bước
8. Khi giải mã:
   - Tạo bảng tra ngược từ mã bit sang ký tự
   - Đọc lần lượt từng bit
   - Khi chuỗi bit tạm thời trùng với một từ mã, khôi phục ký tự tương ứng
9. Chương trình in chi tiết:
   - Bảng mã Shannon
   - Quá trình mã hóa
   - Quá trình giải mã
   - Chuỗi kết quả sau cùng

Phần này giúp quan sát trực tiếp cách mã Shannon được hình thành và cách bộ giải mã khôi phục lại văn bản ban đầu.
