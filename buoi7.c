//MANG CO GIAN

#include <stdio.h>
#include <stdlib.h>

void main1();
int sum_arr(int* arr_addr, int arr_size)
{
	int sum = 0;
    for (int i = 0; i < arr_size; i++)
    {
        sum += arr_addr[i];
    }
    return sum;
}

// struct để miêu tả đối tượng là mang_co_dan
typedef struct
{
	int* vung_nho;// địa chỉ vùng nhớ của mãng
	int so_luong;// số lượng lượng phần tử trong mãng

} mang_co_dan;

// viết hàm để khởi tạo mạng
void array_init(mang_co_dan* addr_ptr, int so_luong)
{
	// cấp phát động cho vùng nhớ của mang_co_dan
	addr_ptr->vung_nho = malloc(so_luong * 4);
	// gán số lượng cho mang_co_dan
	addr_ptr->so_luong = so_luong;
}

void array_set_val(mang_co_dan* addr_ptr, int index, int val)
{
	// set giá trị của mang_co_dan
	addr_ptr->vung_nho[index] = val;
}

int array_get_val(mang_co_dan* addr_ptr, int index)
{
	// lấy giá trị của mang_co_dan ra
	return addr_ptr->vung_nho[index];
}

void array_resize(mang_co_dan* addr_ptr, int size)
{
	// cấp phát vùng nhớ mới với kích thước mới
	int* vung_nho_moi = malloc(size * 4);
	int* vung_nho_cu = addr_ptr->vung_nho;
	// copy dữ liệu từ vùng nhớ cũ sang vùng nhớ mới
	for (int i = 0; i < addr_ptr->so_luong; i++)
	{
		vung_nho_moi[i] = vung_nho_cu[i];
		if (size <= i)break;
	}

	// gán lại số lượng phân tử với size mới
	addr_ptr->vung_nho = vung_nho_moi;
	addr_ptr->so_luong = size;

	// xóa vùng nhớ cũ
	free(vung_nho_cu);
}

void array_show(mang_co_dan* addr_ptr)
{
	printf("{");
	for (int i = 0; i < addr_ptr->so_luong; i++)
	{
		printf("%d ", addr_ptr->vung_nho[i]);
	}
	printf("}\n");
}

int array_sum(mang_co_dan* addr_prt)
{
	int sum = 0;
	for (int i = 0; i < addr_prt->so_luong; i++)
	{
		sum += addr_prt->vung_nho[i];
	}
	return sum;
}

// LINKED_LIST

// tạo struct để miêu tả đối tượng là node
// địa chỉ của node tiếp theo
// giá trị của node
typedef struct{
    void* next_node;
    int value;
} node;

// tạo struct để miểu tả đối tượng là linked_list
// địa chỉ node đầu tiên
// toàn bộ số lượng node
typedef struct{
    node* root_node;
    int size;
} linked_list;

// viết hàm: khởi tạo linked_list
void linked_list_init(linked_list* ll){
    ll->root_node = NULL;
    ll->size = 0;
}

// viết hàm: để thêm một node vào cuối linked_list
void linked_list_add_node(linked_list* ll, int val){
    node* n = malloc(sizeof(node));
    n->next_node = NULL;
    n->value = val;

    if(ll->root_node == NULL){
        ll->root_node = n;
    }
    else{
        node* temp = ll->root_node;

        for(int i = 0; i < ll->size - 1; i++){ // 3
            temp = (node*)(temp->next_node); // 2. null
        }
        temp->next_node = n;
    } ll->size++;
}

// Hàm lấy giá trị của node tại vị trí index (bắt đầu từ 0)
int linked_list_get_value(linked_list* ll, int index){
    node* temp = ll->root_node;
    for(int i = 0; i < index; i++){ // 3
        temp = (node*)(temp->next_node); // 3. null
    }
    return temp->value;
}

void linked_list_show_all_node(linked_list* ll){ // Hàm hiển thị tất cả các node
    node* temp = ll->root_node;
    for(int i = 0; i < ll->size; i++){
        printf("%d\n",temp->value);
        temp = (node*)(temp->next_node);
    }
}
void linked_list_remove_node(linked_list* ll, int index){ // Hàm xóa node tại vị trí index
    node* node_del;

    if(index == 0){
        node_del = ll->root_node;
        ll->root_node = node_del->next_node;
    }
    else{
        node* temp = ll->root_node;
        for(int i = 0; i < index - 1; i++){ // 3
            temp = (node*)(temp->next_node); // 2. 3
        }
        node_del = temp->next_node;
        temp->next_node = node_del->next_node;
    }
    free(node_del);
    ll->size--;
}
void linked_list_insert_node(linked_list* ll, int index, int val){ // Hàm chèn node vào vị trí bất kỳ
    node* n = malloc(sizeof(node));
    n->next_node = NULL;
    n->value = val;
    if (index == 0){
        ll->root_node = n;
    } else{
    node* temp = ll->root_node;
    for(int i = 0; i < index - 1; i++){ // 3
        temp = (node*)(temp->next_node); // 2. 3
    }
    n->next_node = temp->next_node;
    temp->next_node = n;
    }ll->size++;
}
int main(){
    linked_list l;

    linked_list_init(&l);

    linked_list_add_node(&l,100);
    linked_list_add_node(&l,200);
    linked_list_add_node(&l,300);
    linked_list_add_node(&l,400);

    // printf("%d\n",linked_list_get_value(&l,3));

    // linked_list_remove_node(&l,1);

    linked_list_insert_node(&l,2,1000);

    linked_list_show_all_node(&l);
}