# Câu hỏi giảng viên có thể đặt

1. **Có thể suy ra vị trí mọi đối số từ số bit của kiến trúc không?** ABI, kiểu đối số và bản dựng quyết định cách truyền giá trị. Thanh ghi và stack đều có thể tham gia.
2. **Tại sao dùng hai dấu phần trăm trong demo?** Cặp dấu chỉ tạo một dấu phần trăm khi ở trong mẫu và không tiêu thụ đối số. Nhờ vậy đầu ra dự đoán được.
3. **Memory Read và Disclosure khác nhau thế nào?** Đọc là một thao tác trong tiến trình. Lộ thông tin xảy ra khi dữ liệu vượt qua ranh giới người được phép quan sát.
4. **Vì sao ghi trạng thái có thể ảnh hưởng đến luồng thực thi?** Một điều kiện có thể đọc trạng thái đó để quyết định nhánh tiếp theo.
5. **Vì sao `snprintf` vẫn cần mẫu cố định?** Dung lượng đích giới hạn lượng ghi. Đối số mẫu vẫn quyết định cách diễn giải các đối số.
6. **CWE và CVE khác nhau ra sao?** CWE mô tả một dạng điểm yếu. CVE định danh một trường hợp cụ thể.
7. **Có nên chỉ dựa vào cảnh báo GCC?** Cảnh báo cho biết những gì trình biên dịch có thể suy ra tại lời gọi. Rà soát luồng dữ liệu và kiểm thử đầu ra bổ sung cho bước này.
