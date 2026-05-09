# -*- coding: utf-8 -*-
from .platform_client import PlatformClient

class PlatformIntegration:
    def __init__(self, base_url, username=None, password=None, token=None):
        """
        初始化平台集成
        :param base_url: 平台API基础URL
        :param username: 用户名
        :param password: 密码
        :param token: JWT令牌
        """
        self.client = PlatformClient(base_url, token)
        self.base_url = base_url
        self.username = username
        self.password = password
        
        # 如果提供了用户名和密码，自动登录
        if username and password:
            login_result = self.client.login(username, password)
            if login_result.get("code") == 200:
                print("登录成功")
            else:
                print("登录失败: {}".format(login_result.get('msg')))
    
    def upload_simulation_results(self, result_file):
        """
        上传CAE仿真结果
        :param result_file: 仿真结果文件路径
        :return: 上传结果
        """
        print("正在上传仿真结果: {}".format(result_file))
        result = self.client.upload_simulation_data(result_file)
        if result.get("code") == 200:
            msg = result.get('msg')
            if isinstance(msg, unicode):
                msg = msg.encode('utf-8')
            print("上传成功: {}".format(msg))
        else:
            msg = result.get('msg')
            if isinstance(msg, unicode):
                msg = msg.encode('utf-8')
            print("上传失败: {}".format(msg))
        return result
    
    def get_experiment_list(self, model_id):
        """
        获取实验数据列表
        :param model_id: 数字模型ID
        :return: 数据列表
        """
        print("获取数字模型 {} 的实验数据列表".format(model_id))
        result = self.client.get_experiment_data_list(model_id)
        if result.get("code") == 200:
            data = result.get("data")
            # 处理不同的数据格式
            if isinstance(data, list):
                data_list = data
            else:
                data_list = data.get("data", []) if isinstance(data, dict) else []
            print("找到 {} 条实验数据".format(len(data_list)))
            for item in data_list:
                print("ID: {}, 名称: {}".format(item.get('id'), item.get('name')))
            return data_list
        else:
            print("查询失败: {}".format(result.get('msg')))
            return []
    
    def get_experiment_data(self, data_id, split_start=None, split_end=None):
        """
        获取实验数据详情
        :param data_id: 实验数据ID
        :param split_start: 起始行
        :param split_end: 结束行
        :return: 数据详情
        """
        print("获取实验数据，ID: {}".format(data_id))
        result = self.client.get_experiment_data(data_id, split_start, split_end)
        if result.get("code") == 200:
            data = result.get("data")
            print("数据获取成功，行数: {}".format(len(data) if data else 0))
            return data
        else:
            print("获取失败: {}".format(result.get('msg')))
            return None
    
    def convert_h5_to_csv(self, h5_file_path):
        """
        调用平台h5文件转csv文件接口
        :param h5_file_path: h5文件路径
        :return: 转换结果，包含生成的csv文件路径
        """
        try:
            print("调用平台h5转csv接口: {}".format(h5_file_path))
            result = self.client.h5_to_csv(h5_file_path)
            if result.get("code") == 200:
                print("H5转CSV成功")
                return result
            else:
                msg = result.get('msg')
                if isinstance(msg, unicode):
                    msg = msg.encode('utf-8')
                print("H5转CSV失败: {}".format(msg))
                return result
        except Exception as e:
            print("Exception in convert_h5_to_csv: {}".format(str(e)))
            return {"code": 500, "msg": "H5转CSV异常: {}".format(str(e))}