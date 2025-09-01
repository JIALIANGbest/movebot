from setuptools import find_packages, setup

package_name = 'movebot_app'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        ('share/' + package_name + '/config', ['config/movebot_control.yaml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='ros2',
    maintainer_email='ros2@todo.todo',
    description='TODO: Package description',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'robot_pose_init=movebot_app.robot_pose_init:main',
            'get_robot_pose=movebot_app.get_robot_pose:main',
            'movebot_control=movebot_app.movebot_control:main',
            'speaker=movebot_app.speaker:main',
        ],
    },
)
