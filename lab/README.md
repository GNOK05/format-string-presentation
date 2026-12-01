# Yêu cầu thực hiện

Cho file chương trình vul.c dựa trên bài giảng nhưng có các thay đổi sau:

- Chương trình chạy với tham số dòng lệnh là mã sinh viên (phải đúng mã của 1 thành viên nhóm).

- Chương trình sẽ tùy biến kích thước buffer, kiểu dữ liệu biến mục tiêu, giá trị mới biến mục tiêu cần ghi đè. Thông tin này sẽ được in ra khi chạy.

- Sinh viên được yêu cầu nhập vào payload cho format string để đạt được mục tiêu là ghi đè giá trị biến mục tiêu. Payload này cần chuẩn bị dưới dạng file input.txt và điều hướng làm input cho chương trình, ví dụ chạy $vul \< input.txt

Nhiệm vụ của sinh viên là ghi lại video màn hình và thuyết minh toàn bộ quá trình tấn công, gồm các bước

- Thể hiện thông tin các thông số đầu vào (mã sinh viên, kích thước buffer, kiểu biến mục tiêu, giá trị biến ban đầu)

- Nhập chuỗi format string thử nghiệm để tìm ra vị trí offset của biến đích trên ngăn xếp

- Script tạo payload cho format string

- Thực hiện tấn công chương trình vul.c để thay đổi giá trị biến đích theo yêu cầu

Sinh viên cũng cần làm một file thuyết trình dạng powerpoint, cho 10 phút trình bày, mô tả lại

- Phân công công việc của các thành viên trong nhóm

- Trình bày lại các bước thực hiện kèm theo sơ đồ

- Cần có ảnh chụp màn hình đối với các bước thực hiện tính toán

Video cần được upload lên youtube, đặt ở chế độ **unlisted** (không công khai). Sinh viên nộp file payload input.txt, file thuyết trình và đường link video theo form nộp bài sẽ thông báo trên trang Classroom.

**Lưu ý**: Sinh viên được sử dụng AI hỗ trợ quá trình thực hiện, song phải nêu rõ trong video và tài liệu thuyết trình những nội dung nào sử dụng AI và mức độ áp dụng. Các mức độ áp dụng được phân loại cần làm rõ gồm:

- Dùng AI để tranh luận và phản biện để tìm ra giải pháp, sau đó sinh viên tự triển khai.

- AI đóng vai trò đồng sáng tạo nội dung từng phần theo thiết kế của sinh viên, sinh viên biên tập lại, chỉnh sửa và chịu trách nhiệm nội dung. Cần làm rõ ý tưởng của sinh viên là gì, AI thực hiện những phần nào.

- AI tạo sinh thiết kế và triển khai theo yêu cầu prompt của sinh viên. Sinh viên đóng vai trò người viết prompt và ghép nối lại sản phẩm cuối.

