#include <QApplication>
#include <QLabel>
#include <QString>
#include "rclcpp/rclcpp.hpp"
#include "status_interface/msg/system_status.hpp"

using SystemStatus = status_interface::msg::SystemStatus;
class SysStatusDisplay : public rclcpp::Node {
	public:
		SysStatusDisplay():Node("sys_status_display"){
			subscription = this->create_subscription<SystemStatus>("sys_status",10,[&](const SystemStatus::SharedPtr msg)-> void {	
			label_->setText(get_qstr_from_msg(msg));});
			label_ = new QLabel(get_qstr_from_msg(std::make_shared<SystemStatus>()));
			label_->show();
			}
		QString get_qstr_from_msg(SystemStatus::SharedPtr msg){
			std::stringstream show_str;
			show_str
				<< " -----系统状态可视化工具-----\n"
				<< "data time:\t" << msg->stamp.sec << "\t\n"
				<< "user_name:\t" << msg->host_name << "\t\n"
				<< "cpu usage:\t" << msg->cpu_percent << "\t\n"
				<< "memory usage:\t" << msg->memory_percent << "\t\n"
				<< "-----------------------------\n";
			return QString::fromStdString(show_str.str());
			}
	private:
		rclcpp::Subscription<SystemStatus>::SharedPtr subscription;
 		QLabel* label_;

	};
int main(int argc, char* argv[]){
	rclcpp::init(argc,argv);
	QApplication app(argc,argv);
	auto node = std::make_shared<SysStatusDisplay>();
	std::thread spin_thread([&]() ->void{rclcpp::spin(node);});
	spin_thread.detach();
	app.exec();
	rclcpp::shutdown();
	return 0;
}
